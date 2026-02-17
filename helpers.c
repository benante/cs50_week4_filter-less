#include "helpers.h"
#include <stdio.h>
#include <math.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    // Loop through rows
    for (int i = 0; i < height; i++)
    {
        // Inner loop through each row element
        for (int j = 0; j < width; j++)
        {
            // get average rgb (as a rounded float) and apply to each
            float average = round((image[i][j].rgbtBlue + image[i][j].rgbtGreen + image[i][j].rgbtRed) / 3.0);
            image[i][j].rgbtBlue = average;
            image[i][j].rgbtGreen = average;
            image[i][j].rgbtRed = average;
        }
    }
    return;
}

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    // Loop through rows
    for (int i = 0; i < height; i++)
    {
        // Inner loop through each row element
        for (int j = 0; j < width; j++)
        {
            // Apply sepia formula to each color, rounding the result and converting it into an int
            int sepiaRed = round(.393 * image[i][j].rgbtRed + .769 * image[i][j].rgbtGreen + .189 * image[i][j].rgbtBlue);
            int sepiaGreen = round(.349 * image[i][j].rgbtRed + .686 * image[i][j].rgbtGreen + .168 * image[i][j].rgbtBlue);
            int sepiaBlue = round(.272 * image[i][j].rgbtRed + .534 * image[i][j].rgbtGreen + .131 * image[i][j].rgbtBlue);

            // Set array elements to new sepia values, capping to 255 with ternary operator
            image[i][j].rgbtRed = (sepiaRed > 255) ? 255 : sepiaRed;
            image[i][j].rgbtGreen = (sepiaGreen > 255) ? 255 : sepiaGreen;
            image[i][j].rgbtBlue = (sepiaBlue > 255) ? 255 : sepiaBlue;
        }
    }

    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    // Loop through rows
    for (int i = 0; i < height; i++)
    {
        // Inner loop through each row element.
        // Initialize the first element on the left and the last on the right side, end the loop when they meet in the middle
        for (int left = 0, right = width - 1; left < right; left++, right--)
        {
            // Swap element left to right
            RGBTRIPLE temp = image[i][left];
            image[i][left] = image[i][right];
            image[i][right] = temp;
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    // Define arrays of coordinates for neighbour elements, where nCoordX and nCoordY go along at the same time
    // For instance [-1][-1], [-1][0], [-1][+1] for the group above the iterated element. Edge cases (like first or last row for instance) are indicated below
    int nCoordX[] = {-1, -1, -1, 0, 1, 1, 1, 0};
    int nCoordY[] = {-1, 0, 1, 1, 1, 0, -1, -1};
    int neighbours = 8;

    RGBTRIPLE copyArray[height][width];

    for (int row = 0; row < height; row++)
    {
        for (int col = 0; col < width; col++)
        {
            copyArray[row][col] = image[row][col];
            // copyArray[row][col].rgbtRed = image[row][col].rgbtRed;
            // copyArray[row][col].rgbtGreen = image[row][col].rgbtGreen;
            // copyArray[row][col].rgbtBlue = image[row][col].rgbtBlue;
            // printf("Copy: %i vs Original: %i\n", copyArray[row][col].rgbtBlue, image[row][col].rgbtBlue);

            float averageRed = 0;
            float averageGreen = 0;
            float averageBlue = 0;

            // Neighbours count, as some element have only 3 neighbours, some 6, some 8
            int nCount = 0;

            // For each element iterate around to find neighbours
            for (int i = 0; i < neighbours; i++)
            {
                // If the neighbour's coordinates go beyond the edges, skip them with "continue"
                if (row + nCoordX[i] < 0 || row + nCoordX[i] > height || col + nCoordY[i] < 0 || col + nCoordY[i] > width)
                    continue;
                else
                {
                    nCount++;
                    averageRed += copyArray[row + nCoordX[i]][col + nCoordY[i]].rgbtRed;
                    averageGreen += copyArray[row + nCoordX[i]][col + nCoordY[i]].rgbtGreen;
                    averageBlue += copyArray[row + nCoordX[i]][col + nCoordY[i]].rgbtBlue;
                }
            }
            image[row][col].rgbtRed = round(averageRed / nCount);
            image[row][col].rgbtGreen = round(averageGreen / nCount);
            image[row][col].rgbtBlue = round(averageBlue / nCount);
        }
    }
    return;
}

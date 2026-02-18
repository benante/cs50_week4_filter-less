#include "helpers.h"
#include <stdio.h>
#include <math.h>
#include <string.h>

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
    // Define arrays of coordinates for the 3 x 3 grid elements, where gCoordX and gCoordY go along at the same time
    // For instance [-1][-1], [-1][0], [-1][+1] for the group above the iterated element. Edge cases in IF statement below
    int gCoordX[] = {-1, -1, -1, 0, 0, 0, 1, 1, 1};
    int gCoordY[] = {-1, 0, 1, 1, 0, -1, -1, 0, 1};
    int gridElements = 9;

    // Create copy of original array
    RGBTRIPLE copyArray[height][width];
    memcpy(copyArray, image, sizeof(RGBTRIPLE) * height * width);

    for (int row = 0; row < height; row++)
    {
        for (int col = 0; col < width; col++)
        {
            float averageRed = 0;
            float averageGreen = 0;
            float averageBlue = 0;

            // Neighbours count, as some have 3, some 6, most 8
            int nCount = 0;

            // For each element iterate around to find neighbours
            for (int i = 0; i < gridElements; i++)
            {
                // If the grid elements' coordinates go beyond the edges, skip them with "continue"
                if (row + gCoordX[i] < 0 || row + gCoordX[i] > height - 1 || col + gCoordY[i] < 0 || col + gCoordY[i] > width - 1)
                    continue;
                else
                {
                    nCount++;
                    averageRed += copyArray[row + gCoordX[i]][col + gCoordY[i]].rgbtRed;
                    averageGreen += copyArray[row + gCoordX[i]][col + gCoordY[i]].rgbtGreen;
                    averageBlue += copyArray[row + gCoordX[i]][col + gCoordY[i]].rgbtBlue;
                }
            }
            image[row][col].rgbtRed = (int)round(averageRed / nCount);
            image[row][col].rgbtGreen = (int)round(averageGreen / nCount);
            image[row][col].rgbtBlue = (int)round(averageBlue / nCount);
        }
    }
    return;
}

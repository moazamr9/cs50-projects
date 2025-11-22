#include "helpers.h"
#include <math.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    // Loop over all rows.
    for (int i = 0; i < height; i++)
    {
        // Loop over all pexils on the row.
        for (int j = 0; j < width; j++)
        {
            // Calc the average for the red, green and blue.
            float average =
                (image[i][j].rgbtBlue + image[i][j].rgbtRed + image[i][j].rgbtGreen) / 3.0;

            // Round the number to the nearest int and change all colors to the gray scale.
            image[i][j].rgbtRed = (int) round(average);
            image[i][j].rgbtGreen = image[i][j].rgbtRed;
            image[i][j].rgbtBlue = image[i][j].rgbtRed;
        }
    }

    // Exit the function.
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    // Loop over all rows of the image.
    for (int i = 0; i < height; i++)
    {
        // Loop over the pixels on the row.
        for (int j = 0; j < width / 2; j++)
        {
            // Copy the left pixel color to another variable.
            RGBTRIPLE copy;
            copy.rgbtRed = image[i][j].rgbtRed;
            copy.rgbtGreen = image[i][j].rgbtGreen;
            copy.rgbtBlue = image[i][j].rgbtBlue;

            // Put the right pixel value on the left one.
            image[i][j].rgbtRed = image[i][width - (j + 1)].rgbtRed;
            image[i][j].rgbtGreen = image[i][width - (j + 1)].rgbtGreen;
            image[i][j].rgbtBlue = image[i][width - (j + 1)].rgbtBlue;

            // Put the copied pixel on the right one.
            image[i][width - (j + 1)].rgbtRed = copy.rgbtRed;
            image[i][width - (j + 1)].rgbtGreen = copy.rgbtGreen;
            image[i][width - (j + 1)].rgbtBlue = copy.rgbtBlue;
        }
    }

    // Exit the function.
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    // Making a copy to put the original photo in it.
    RGBTRIPLE copy[height][width];

    // Loop over the photo rows.
    for (int i = 0; i < height; i++)
    {
        // Loop over each pixel of the row.
        for (int j = 0; j < width; j++)
        {
            // Copy the pixel for the original photo.
            copy[i][j].rgbtRed = image[i][j].rgbtRed;
            copy[i][j].rgbtGreen = image[i][j].rgbtGreen;
            copy[i][j].rgbtBlue = image[i][j].rgbtBlue;
        }
    }

    // Loop over rows of the image.
    for (int i = 0; i < height; i++)
    {
        // Loop over each pixel of the row.
        for (int j = 0; j < width; j++)
        {
            // Make a variable to store the sum of the red, blue and green values for the 3x3 box.
            int rgbsum[3];

            // Red color.
            rgbsum[0] = 0;

            // Green color.
            rgbsum[1] = 0;

            // Blue color.
            rgbsum[2] = 0;

            // Make a variable to store the number of the valid pixels on the 3x3 box.
            float pixels_count = 0.0;

            // Loop over the 3x3 box rows.
            for (int x = -1; x < 2; x++)
            {
                // Loop over the rows pixels.
                for (int y = -1; y < 2; y++)
                {
                    // Check if the pixel existing.
                    if (((i + x >= 0) && (i + x < height)) && ((j + y >= 0) && (j + y < width)))
                    {
                        // Add the pixel value to the rgbsum array.
                        rgbsum[0] += copy[i + x][j + y].rgbtRed;
                        rgbsum[1] += copy[i + x][j + y].rgbtGreen;
                        rgbsum[2] += copy[i + x][j + y].rgbtBlue;

                        // Add one to the pixel counter.
                        pixels_count++;
                    }
                }
            }

            // Divide the rgbsum by pixels_count to get the average and round then store it.
            image[i][j].rgbtRed = (int) round(rgbsum[0] / pixels_count);
            image[i][j].rgbtGreen = (int) round(rgbsum[1] / pixels_count);
            image[i][j].rgbtBlue = (int) round(rgbsum[2] / pixels_count);
        }
    }

    // Exit function.
    return;
}

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    // Make a copy of the original image.
    RGBTRIPLE copy[height][width];

    // Loop over the photo rows.
    for (int i = 0; i < height; i++)
    {
        // Loop over each pixel of the row.
        for (int j = 0; j < width; j++)
        {
            // Copy the pixel for the original photo.
            copy[i][j].rgbtRed = image[i][j].rgbtRed;
            copy[i][j].rgbtGreen = image[i][j].rgbtGreen;
            copy[i][j].rgbtBlue = image[i][j].rgbtBlue;
        }
    }

    // Loop over the photo rows.
    for (int i = 0; i < height; i++)
    {
        // Loop over each pixel of the row.
        for (int j = 0; j < width; j++)
        {
            // Make an array to to sore the Gx and Gy for each color.
            int gradient[3];

            // Make an array to store the 3x3 box on it.
            RGBTRIPLE GxGy[3][3];

            // Loop over the three colors.
            for (int a = 0; a < 3; a++)
            {
                // Loop over the rows.
                for (int x = -1; x < 2; x++)
                {
                    // Loop over the pixels.
                    for (int y = -1; y < 2; y++)
                    {
                        // Check if the pixel exists or not.
                        if (((i + x >= 0) && (i + x < height)) && ((j + y >= 0) && (j + y < width)))
                        {
                            // Pixel exists so copy it to the array.
                            GxGy[x + 1][y + 1].rgbtRed = copy[i + x][j + y].rgbtRed;
                            GxGy[x + 1][y + 1].rgbtGreen = copy[i + x][j + y].rgbtGreen;
                            GxGy[x + 1][y + 1].rgbtBlue = copy[i + x][j + y].rgbtBlue;
                        }
                        else
                        {
                            // Pixel not exest so set it to zero values.
                            GxGy[x + 1][y + 1].rgbtRed = 0;
                            GxGy[x + 1][y + 1].rgbtGreen = 0;
                            GxGy[x + 1][y + 1].rgbtBlue = 0;
                        }
                    }
                }
            }
            // Make an array to store the gx for colors.
            int Gx[3];

            // Calc gx for each color.
            Gx[0] = GxGy[0][0].rgbtRed * -1 + GxGy[0][1].rgbtRed * 0 + GxGy[0][2].rgbtRed * 1 +
                    GxGy[1][0].rgbtRed * -2 + GxGy[1][1].rgbtRed * 0 + GxGy[1][2].rgbtRed * 2 +
                    GxGy[2][0].rgbtRed * -1 + GxGy[2][1].rgbtRed * 0 + GxGy[2][2].rgbtRed * 1;
            Gx[1] = GxGy[0][0].rgbtGreen * -1 + GxGy[0][1].rgbtGreen * 0 +
                    GxGy[0][2].rgbtGreen * 1 + GxGy[1][0].rgbtGreen * -2 +
                    GxGy[1][1].rgbtGreen * 0 + GxGy[1][2].rgbtGreen * 2 +
                    GxGy[2][0].rgbtGreen * -1 + GxGy[2][1].rgbtGreen * 0 + GxGy[2][2].rgbtGreen * 1;
            Gx[2] = GxGy[0][0].rgbtBlue * -1 + GxGy[0][1].rgbtBlue * 0 + GxGy[0][2].rgbtBlue * 1 +
                    GxGy[1][0].rgbtBlue * -2 + GxGy[1][1].rgbtBlue * 0 + GxGy[1][2].rgbtBlue * 2 +
                    GxGy[2][0].rgbtBlue * -1 + GxGy[2][1].rgbtBlue * 0 + GxGy[2][2].rgbtBlue * 1;

            // Make an array to store the gy for colors.
            int Gy[3];

            // Calc gy for each color.
            Gy[0] = GxGy[0][0].rgbtRed * -1 + GxGy[1][0].rgbtRed * 0 + GxGy[2][0].rgbtRed * 1 +
                    GxGy[0][1].rgbtRed * -2 + GxGy[1][1].rgbtRed * 0 + GxGy[2][1].rgbtRed * 2 +
                    GxGy[0][2].rgbtRed * -1 + GxGy[1][2].rgbtRed * 0 + GxGy[2][2].rgbtRed * 1;
            Gy[1] = GxGy[0][0].rgbtGreen * -1 + GxGy[1][0].rgbtGreen * 0 +
                    GxGy[2][0].rgbtGreen * 1 + GxGy[0][1].rgbtGreen * -2 +
                    GxGy[1][1].rgbtGreen * 0 + GxGy[2][1].rgbtGreen * 2 +
                    GxGy[0][2].rgbtGreen * -1 + GxGy[1][2].rgbtGreen * 0 + GxGy[2][2].rgbtGreen * 1;
            Gy[2] = GxGy[0][0].rgbtBlue * -1 + GxGy[1][0].rgbtBlue * 0 + GxGy[2][0].rgbtBlue * 1 +
                    GxGy[0][1].rgbtBlue * -2 + GxGy[1][1].rgbtBlue * 0 + GxGy[2][1].rgbtBlue * 2 +
                    GxGy[0][2].rgbtBlue * -1 + GxGy[1][2].rgbtBlue * 0 + GxGy[2][2].rgbtBlue * 1;

            // Loop over each color to calc its new value.
            for (int z = 0; z < 3; z++)
            {
                // Calc the value of the color.
                gradient[z] = (int) round(sqrt(Gx[z] * Gx[z] + Gy[z] * Gy[z]));

                // Check if the value of the color is valid.
                if (gradient[z] > 255)
                {
                    // Make it 255 becuase this is the biggest valid number.
                    gradient[z] = 255;
                }
            }

            // Lastly put the value in the pixel of the image.
            image[i][j].rgbtRed = gradient[0];
            image[i][j].rgbtGreen = gradient[1];
            image[i][j].rgbtBlue = gradient[2];
        }
    }

    // Exit function.
    return;
}

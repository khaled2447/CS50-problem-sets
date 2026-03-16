#include "helpers.h"
#include <math.h>

void grayscale_calc(RGBTRIPLE *pixelp, RGBTRIPLE pixel);

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE current_pixel;

    for (int i = 0; i < height; i++)
    {
        for (int l = 0; l < width; l++)
        {
            current_pixel = image[i][l];
            grayscale_calc(&current_pixel, current_pixel);
            image[i][l] = current_pixel;
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE row[width];
    for (int i = 0; i < height; i++)
    {
        for (int l = 0; l < width; l++)
        {
            row[l] = image[i][l];
        }
        for (int j = width - 1, z = 0; j > -1; j--, z++)
        {
            image[i][z] = row[j];
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE newimage[height][width];
    for (int i = 0; i < height; i++)
    {
        for (int l = 0; l < width; l++)
        {
            float totalb = 0, totalg = 0, totalr = 0, counter = 0;
            for (int j = i - 1; j <= i + 1; j++)
            {
                for (int x = l - 1; x <= l + 1; x++)
                {
                    if (j >= 0 && x >= 0 && x < width && j < height)
                    {
                        totalb += image[j][x].rgbtBlue;
                        totalg += image[j][x].rgbtGreen;
                        totalr += image[j][x].rgbtRed;
                        counter++;
                    }
                }
            }
            newimage[i][l].rgbtBlue = round(totalb / counter);
            newimage[i][l].rgbtGreen = round(totalg / counter);
            newimage[i][l].rgbtRed = round(totalr / counter);
        }
    }
    for (int i = 0; i < height; i++)
    {
        for (int l = 0; l < width; l++)
        {
            image[i][l] = newimage[i][l];
        }
    }

    return;
}

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    int Gx[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
    int Gy[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};
    RGBTRIPLE newimage[height][width];
    for (int i = 0; i < height; i++)
    {
        for (int l = 0; l < width; l++)
        {
            float totalbx = 0, totalgx = 0, totalrx = 0, totalby = 0, totalgy = 0, totalry = 0;
            for (int j = i - 1, kerni = 0; j <= i + 1; j++, kerni++)
            {
                for (int x = l - 1, kernl = 0; x <= l + 1; x++, kernl++)
                {
                    if (j >= 0 && x >= 0 && x < width && j < height)
                    {
                        totalbx += image[j][x].rgbtBlue * Gx[kerni][kernl];
                        totalgx += image[j][x].rgbtGreen * Gx[kerni][kernl];
                        totalrx += image[j][x].rgbtRed * Gx[kerni][kernl];
                        totalby += image[j][x].rgbtBlue * Gy[kerni][kernl];
                        totalgy += image[j][x].rgbtGreen * Gy[kerni][kernl];
                        totalry += image[j][x].rgbtRed * Gy[kerni][kernl];
                    }
                }
            }
            if (round(sqrt(totalbx * totalbx + totalby * totalby)) < 255)
                newimage[i][l].rgbtBlue = round(sqrt(totalbx * totalbx + totalby * totalby));
            else
                newimage[i][l].rgbtBlue = 255;

            if (round(sqrt(totalgx * totalgx + totalgy * totalgy)) < 255)
                newimage[i][l].rgbtGreen = round(sqrt(totalgx * totalgx + totalgy * totalgy));
            else
                newimage[i][l].rgbtGreen = 255;

            if (round(sqrt(totalrx * totalrx + totalry * totalry)) < 255)
                newimage[i][l].rgbtRed = round(sqrt(totalrx * totalrx + totalry * totalry));
            else
                newimage[i][l].rgbtRed = 255;
        }
    }
    for (int i = 0; i < height; i++)
    {
        for (int l = 0; l < width; l++)
        {
            image[i][l] = newimage[i][l];
        }
    }

    return;
}

void grayscale_calc(RGBTRIPLE *pixelp, RGBTRIPLE pixel)
{
    float average = (pixel.rgbtBlue + pixel.rgbtGreen + pixel.rgbtRed) / 3.0;
    average = round(average);
    pixel.rgbtBlue = average;
    pixel.rgbtGreen = average;
    pixel.rgbtRed = average;
    *pixelp = pixel;
}

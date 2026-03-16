#include "helpers.h"
#include <math.h>

void grayscale_calc(RGBTRIPLE *pixelp, RGBTRIPLE pixel);
void sepia_calc(RGBTRIPLE *pixelp, RGBTRIPLE pixel);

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

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE current_pixel;

    for (int i = 0; i < height; i++)
    {
        for (int l = 0; l < width; l++)
        {
            current_pixel = image[i][l];
            sepia_calc(&current_pixel, current_pixel);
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

void grayscale_calc(RGBTRIPLE *pixelp, RGBTRIPLE pixel)
{
    float average = (pixel.rgbtBlue + pixel.rgbtGreen + pixel.rgbtRed) / 3.0;
    average = round(average);
    pixel.rgbtBlue = average;
    pixel.rgbtGreen = average;
    pixel.rgbtRed = average;
    *pixelp = pixel;
}

void sepia_calc(RGBTRIPLE *pixelp, RGBTRIPLE pixel)
{
    int red, green, blue;
    red = round(pixel.rgbtBlue * 0.189 + pixel.rgbtGreen * 0.769 + pixel.rgbtRed * 0.393);
    if (red > 255)
    {
        red = 255;
    }
    green = round(pixel.rgbtBlue * 0.168 + pixel.rgbtGreen * 0.686 + pixel.rgbtRed * 0.349);
    if (green > 255)
    {
        green = 255;
    }
    blue = round(pixel.rgbtBlue * 0.131 + pixel.rgbtGreen * 0.534 + pixel.rgbtRed * 0.272);
    if (blue > 255)
    {
        blue = 255;
    }
    pixel.rgbtBlue = blue;
    pixel.rgbtGreen = green;
    pixel.rgbtRed = red;

    *pixelp = pixel;
}

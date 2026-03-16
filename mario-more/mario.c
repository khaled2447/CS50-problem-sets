#include <cs50.h>
#include <stdio.h>

int main(void)
{
    int height;
    int counter = 0;
    do
    {
        height = get_int("what is the height? ");
    }
    while (height <= 0);

    for (int i = height; i > 0; i--)
    {
        counter++;
        for (int s = i - 1; s > 0; s--)
        {
            printf(" ");
        }
        for (int l = 0; l < counter; l++)
        {
            printf("#");
        }

        printf("  ");

        for (int r = 0; r < counter; r++)
        {
            printf("#");
        }

        printf("\n");
    }
}

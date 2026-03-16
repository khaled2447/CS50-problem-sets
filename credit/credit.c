#include <cs50.h>
#include <stdio.h>

int checksum(long);

int main()
{
    long number = get_long("what is the number? ");
    if ((checksum(number) % 10) == 0)
    {
        string type;

        if (number / 10000000000000 == 34 || number / 10000000000000 == 37)
        {
            printf("AMEX\n");
        }
        else if (number / 100000000000000 <= 55 && number / 100000000000000 >= 51)
        {
            printf("MASTERCARD\n");
        }
        else if (number / 1000000000000 == 4 || number / 1000000000000000 == 4)
        {
            printf("VISA\n");
        }
        else
        {
            printf("INVALID\n");
        }
    }
    else
        printf("INVALID\n");
}

int checksum(long start)
{
    int counter = 0;
    int final = 0;

    while (start > 0)
    {
        int temp = start % 10;
        start /= 10;
        counter++;

        if (counter % 2 != 0)
        {
            final += temp;
        }
        else
        {
            temp *= 2;

            if (temp < 9)
            {
                final += temp;
            }
            else
            {
                int ttemp = temp % 10;
                temp /= 10;
                final += temp + ttemp;
            }
        }
    }

    return final;
}

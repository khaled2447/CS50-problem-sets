// Write a function to replace vowels with numbers
// Get practice with strings
// Get practice with command line
// Get practice with switch

#include <cs50.h>
#include <stdio.h>

string replace(string);

int main(int argc, string argv[])
{
    if (argc < 2)
    {
        printf("please enter 1 command line argument. ");
        return 1;
    }
    else
    {
        printf("%s\n", replace(argv[1]));
    }
}

string replace(string name)
{
    for (int i = 0; name[i] != '\0'; i++)
    {
        switch (name[i])
        {
            case 'a':
                name[i] = '6';
                break;

            case 'e':
                name[i] = '3';
                break;

            case 'i':
                name[i] = '1';
                break;

            case 'o':
                name[i] = '0';
                break;
        }
    }
    return name;
}

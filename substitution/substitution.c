#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, string argv[])
{
    if (argc != 2)
    {
        printf("Please input key.\n");
        return 1;
    }

    string key = argv[1];
    char *keycheck = malloc(26 * sizeof(char));

    for (int i = 0; i < 26; i++)
    {
        keycheck[i] = 'A';
    }

    for (int i = 0; i < 26; i++)
    {
        if (isalpha(key[i]))
        {
            if (isupper(key[i]))
            {
                key[i] = tolower(key[i]);
                if (keycheck[key[i] - 97] == 'A')
                {
                    keycheck[key[i] - 97] = key[i];
                }
                else
                {
                    printf("No repeat characters.\n");
                    return 1;
                }
            }
            else
            {
                if (keycheck[key[i] - 97] == 'A')
                    keycheck[key[i] - 97] = key[i];
                else
                {
                    printf("No repeat characters.\n");
                    return 1;
                }
            }
        }
        else
        {
            printf("alphabetical characters only\n");
            return 1;
        }
    }
    for (int i = 0, count = 0; i < 26; i++)
    {
        if (keycheck[i] == 'A')
        {
            count++;
        }
        if (count > 1)
        {
            printf("please enter 26 characters\n");
            return 1;
        }
    }

    string plaintext = get_string("plaintext: ");
    for (int i = 0; plaintext[i] != '\0'; i++)
    {
        if (isalpha(plaintext[i]))
        {
            if (isupper(plaintext[i]))
            {
                plaintext[i] = (key[tolower(plaintext[i]) - 97]);
                plaintext[i] = toupper(plaintext[i]);
            }
            else
            {
                plaintext[i] = key[plaintext[i] - 97];
            }
        }
    }

    printf("ciphertext: %s", plaintext);

    printf("\n");
    free(keycheck);
    return 0;
}

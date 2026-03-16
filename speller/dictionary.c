// Implements a dictionary's functionality

#include "dictionary.h"
#include <cs50.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <strings.h>

// Represents a node in a hash table
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

// TODO: Choose number of buckets in hash table
const unsigned int N = 17576;

// Hash table
node *table[N];

// loaded nodes counter
int wordnum = 0;

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    int currenthash = hash(word);

    if (table[currenthash] == NULL)
        return false;

    else if (strcasecmp(word, table[currenthash]->word) == 0)
        return true;
    else
    {
        node *nav = table[currenthash];

        while (nav != NULL)
        {
            if (strcasecmp(word, nav->word) == 0)
                return true;
            else
                nav = nav->next;
        }
        return false;
    }
}

// Hashes word to a number
unsigned int hash(const char *word)
{
    // TODO: Improve this hash function
    if (word[1] == '\0')
        return (tolower(word[0]) - 'a') * 676;
    else if (word[2] == '\0')
        return ((tolower(word[0]) - 'a') * 676 + (tolower(word[1]) - 'a') * 26);
    else
        return ((tolower(word[0]) - 'a') * 676 + (tolower(word[1]) - 'a') * 26 +
                (tolower(word[2]) - 'a'));
}

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    FILE *dict = fopen(dictionary, "r");
    if (dict == NULL)
        return false;

    for (int i = 0; i < N; i++)
    {
        table[i] = NULL;
    }

    int check = 1;
    int currenthash = 0;

    while (true)
    {
        node *current = malloc(sizeof(node));
        check = fscanf(dict, "%s", current->word);
        if (check == EOF)
        {
            free(current);
            break;
        }
        current->next = NULL;
        currenthash = hash(current->word);
        if (table[currenthash] == NULL)
        {
            table[currenthash] = current;
            wordnum++;
        }
        else
        {
            node *nav = table[currenthash];

            while (nav->next != NULL)
                nav = nav->next;

            nav->next = current;
            wordnum++;
        }
    }
    fclose(dict);
    return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{
    // TODO
    return wordnum;
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    node *nav1 = NULL, *nav2 = NULL;
    for (int i = 0; i < N; i++)
    {
        if (table[i] != NULL)
        {
            if (table[i]->next == NULL)
            {
                free(table[i]);
            }
            else
            {
                nav1 = table[i];

                while (nav1 != NULL)
                {
                    nav2 = nav1->next;
                    free(nav1);
                    nav1 = nav2;
                }
            }
        }
    }
    return true;
}

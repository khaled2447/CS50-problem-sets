#include <cs50.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

int count_letters(string text);
int count_words(string text);
int count_sentences(string text);

int main(void)
{
    double grade;
    string text = get_string("Text: ");

    float words = count_words(text);
    float sentences = count_sentences(text);
    float letters = count_letters(text);

    double L = (100.0 * letters / words);
    double S = (100.0 * sentences / words);

    grade = 0.0588 * L - 0.296 * S - 15.8;
    int newgrade = trunc(round(grade));

    if (grade < 1)
    {
        printf("Before Grade 1\n");
    }
    else if (grade > 16)
    {
        printf("Grade 16+\n");
    }
    else
    {
        printf("Grade %i\n", newgrade);
    }
}

int count_letters(string text)
{
    int total = 0;
    for (int i = 0; text[i] != 0; i++)
    {
        if ((text[i] >= 'a' && text[i] <= 'z') || (text[i] >= 'A' && text[i] <= 'Z'))
        {
            total++;
        }
    }
    return total;
}

int count_words(string text)
{
    int total = 0;
    for (int i = 0; text[i] != 0; i++)
    {
        if (text[i] == ' ')
        {
            total++;
        }
    }
    total++;
    return total;
}

int count_sentences(string text)
{
    int total = 0;
    for (int i = 0; text[i] != 0; i++)
    {
        if (text[i] == '.' || text[i] == '!' || text[i] == '?')
        {
            total++;
        }
    }
    return total;
}

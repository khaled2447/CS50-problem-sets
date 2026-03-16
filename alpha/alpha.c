#include <stdio.h>
#include <cs50.h>
#include <string.h>

int main(void)
{
    string word = get_string("what is your word? ") ;

    int condition = 0 ;
    for(int i = 1 ; i < strlen(word); i++)
    {
        if((int) word[i] < (int) word[i - 1])
        {
            condition = 1 ;
        }
        else
        {
            condition = 0 ;
        }
    }
    if(condition == 0)
    {
        printf("yes \n") ;
    }
    else
    {
        printf("no \n") ;
    }
}


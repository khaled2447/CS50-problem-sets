#include <stdio.h>
#include <cs50.h>

int main(void)
{
    int n ;
    do
    {
        n = get_int("what is the size of the array? ") ;
    }
    while(n < 1) ;

    for(int i = 0, powers[n], thingy = 1; i < n ; i++ )
    {
        powers[i] = thingy ;
        thingy *= 2 ;
        printf("%i\n", powers[i]) ;

    }
}

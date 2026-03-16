#include <stdio.h>
#include <cs50.h>

string validator(int, int, int) ;

int main(void)
{
    printf("what are the 3 values?\n") ;
    int side1, side2, side3 ;

    side1 = get_int("value 1. ") ;
    side2 = get_int("value 2. ") ;
    side3 = get_int("value 3. ") ;

    printf("%s\n", validator(side1, side2, side3)) ;

}

string validator(int a, int b, int c)
{
    if(a > b + c || b > a + c || c > a + b)
    {
        return "false" ;
    }
    else
    {
        return "true" ;
    }
}

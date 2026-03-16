#include <stdio.h>

int main(void)
{
    int z = 0;
    for (int i = 97; i < 123; i++)
    {
        z += i;
    }

    printf("%i", z);
}

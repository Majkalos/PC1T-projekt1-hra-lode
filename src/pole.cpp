#include <stdio.h>
#include "pole.h"

void vytvorPole(char pole[10][10])
{
    int i, j;

    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 10; j++)
        {
            pole[i][j] = '~';
        }
    }
}

void vypisPole(char pole[10][10])
{
    int i, j;

    printf("   A B C D E F G H I J\n");

    for (i = 0; i < 10; i++)
    {
        printf("%2d ", i + 1);

        for (j = 0; j < 10; j++)
        {
            printf("%c ", pole[i][j]);
        }

        printf("\n");
    }
}
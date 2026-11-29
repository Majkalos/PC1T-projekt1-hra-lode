#include <stdio.h>
#include "strelba.h"
#include <stdlib.h>

int vystrel(char pole[10][10])
{
    int radek;
    char sloupec;

    printf("\nZadej radek (1-10): ");
    scanf("%d", &radek);

    printf("Zadej sloupec (A-J): ");
    scanf(" %c", &sloupec);

    if (sloupec >= 'a' && sloupec <= 'j')
    {
        sloupec = sloupec - ('a' - 'A');
    }

    if (pole[radek - 1][sloupec - 'A'] == 'X' ||
        pole[radek - 1][sloupec - 'A'] == 'O')
    {
        return -1;
    }
    else if (pole[radek - 1][sloupec - 'A'] == 'S')
    {
        pole[radek - 1][sloupec - 'A'] = 'X';

        return 1;
    }
    else if (pole[radek - 1][sloupec - 'A'] == '~')
    {
        pole[radek - 1][sloupec - 'A'] = 'O';

        return 0;
    }
}
void vystrelPocitace(char pole[10][10])
{
    int radek;
    int sloupec;

    do
    {
        radek = rand() % 10;
        sloupec = rand() % 10;
    } while (pole[radek][sloupec] == 'X' ||
        pole[radek][sloupec] == 'O');

    printf("\nPocitac strili na %c%d\n",
        'A' + sloupec,
        radek + 1);

    if (pole[radek][sloupec] == 'S')
    {
        printf("\nPocitac strili na %c%d\n",
            'A' + sloupec,
            radek + 1);

        pole[radek][sloupec] = 'X';
    }
    else
    {
        printf("\nPocitac strili na %c%d\n",
            'A' + sloupec,
            radek + 1);

        pole[radek][sloupec] = 'O';
    }
}
int zbylyLode(char pole[10][10])
{
    int i;
    int j;

    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 10; j++)
        {
            if (pole[i][j] == 'S')
            {
                return 1;
            }
        }
    }

    return 0;
}
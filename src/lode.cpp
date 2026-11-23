#include <stdio.h>
#include <stdlib.h>

#include "lode.h"
void rucniRozmisteni(char pole[10][10], int delka)
{
    int radek;
    char sloupec;
    char smer;
    int i;
    int platne;

    do
    {
        platne = 1;

        printf("\nZadej radek (1-10): ");
        scanf("%d", &radek);

        printf("Zadej sloupec (A-J): ");
        scanf(" %c", &sloupec);

        if (sloupec >= 'a' && sloupec <= 'j')
        {
            sloupec = sloupec - ('a' - 'A');
        }

        printf("Smer (H/V): ");
        scanf(" %c", &smer);

        if (radek < 1 || radek > 10 ||
            sloupec < 'A' || sloupec > 'J')
        {
            printf("\nNeplatne souradnice! Zkus to znovu.\n");
            platne = 0;
        }

        if ((smer == 'H' || smer == 'h') &&
            (sloupec - 'A' + delka > 10))
        {
            printf("\nLod presahuje hraci pole! Zkus to znovu.\n");
            platne = 0;
        }

        if ((smer == 'V' || smer == 'v') &&
            (radek - 1 + delka > 10))
        {
            printf("\nLod presahuje hraci pole! Zkus to znovu.\n");
            platne = 0;
        }

        if (smer != 'H' && smer != 'h' &&
            smer != 'V' && smer != 'v')
        {
            printf("\nNeplatny smer! Pouzij H nebo V.\n");
            platne = 0;
        }
        if (smer == 'H' || smer == 'h')
        {
            for (i = 0; i < delka; i++)
            {
                if (!lzeUmistit(pole,
                    radek - 1,
                    sloupec - 'A' + i))
                {
                    printf("\nLode se nesmi dotykat!\n");
                    platne = 0;
                }
            }
        }

        if (smer == 'V' || smer == 'v')
        {
            for (i = 0; i < delka; i++)
            {
                if (!lzeUmistit(pole,
                    radek - 1 + i,
                    sloupec - 'A'))
                {
                    printf("\nLode se nesmi dotykat!\n");
                    platne = 0;
                }
            }
        }


    } while (platne == 0);

    if (smer == 'H' || smer == 'h')
    {
        for (i = 0; i < delka; i++)
        {
            pole[radek - 1][sloupec - 'A' + i] = 'S';
        }
    }
    else
    {
        for (i = 0; i < delka; i++)
        {
            pole[radek - 1 + i][sloupec - 'A'] = 'S';
        }
    }
}
int lzeUmistit(char pole[10][10], int radek, int sloupec)
{
    int i, j;

    for (i = radek - 1; i <= radek + 1; i++)
    {
        for (j = sloupec - 1; j <= sloupec + 1; j++)
        {
            if (i >= 0 && i < 10 &&
                j >= 0 && j < 10)
            {
                if (pole[i][j] == 'S')
                {
                    return 0;
                }
            }
        }
    }

    return 1;
}
void nahodneRozmisteni(char pole[10][10])
{
    int radek;
    int sloupec;

    radek = rand() % 10;
    sloupec = rand() % 10;

    pole[radek][sloupec] = 'S';
}
#include <stdio.h>
#include "strelba.h"
#include <stdlib.h>
void oznacOkoli(char pole[10][10], int radek, int sloupec)
{
    int i, j;
    int radekOd = radek;
    int radekDo = radek;
    int sloupecOd = sloupec;
    int sloupecDo = sloupec;

    while (sloupecOd > 0 && pole[radek][sloupecOd - 1] == 'X')
    {
        sloupecOd--;
    }

    while (sloupecDo < 9 && pole[radek][sloupecDo + 1] == 'X')
    {
        sloupecDo++;
    }

    while (radekOd > 0 && pole[radekOd - 1][sloupec] == 'X')
    {
        radekOd--;
    }

    while (radekDo < 9 && pole[radekDo + 1][sloupec] == 'X')
    {
        radekDo++;
    }

    for (i = radekOd - 1; i <= radekDo + 1; i++)
    {
        for (j = sloupecOd - 1; j <= sloupecDo + 1; j++)
        {
            if (i >= 0 && i < 10 &&
                j >= 0 && j < 10)
            {
                if (pole[i][j] == '~')
                {
                    pole[i][j] = 'O';
                }
            }
        }
    }
}
int vystrel(char pole[10][10])
{
    int radek;
    char sloupec;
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

        if (radek < 1 || radek > 10 ||
            sloupec < 'A' || sloupec > 'J')
        {
            printf("\nNeplatne souradnice! Zkus to znovu.\n");
            platne = 0;
            continue;
        }

        if (pole[radek - 1][sloupec - 'A'] == 'X' ||
            pole[radek - 1][sloupec - 'A'] == 'O')
        {
            printf("\nNa toto misto jsi uz strilel! Zkus jine.\n");
            platne = 0;
        }

    } while (platne == 0);

    if (pole[radek - 1][sloupec - 'A'] == 'S')
    {
        pole[radek - 1][sloupec - 'A'] = 'X';

        if (jePotopena(pole,
            radek - 1,
            sloupec - 'A'))
        {
            oznacOkoli(pole, radek - 1, sloupec - 'A');
            return 2;
        }

        return 1;
    }
    else
    {
        pole[radek - 1][sloupec - 'A'] = 'O';

        return 0;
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
int jePotopena(char pole[10][10], int radek, int sloupec)
{
    int i;

    for (i = sloupec; i >= 0; i--)
    {
        if (pole[radek][i] == '~' || pole[radek][i] == 'O')
        {
            break;
        }

        if (pole[radek][i] == 'S')
        {
            return 0;
        }
    }

    for (i = sloupec + 1; i < 10; i++)
    {
        if (pole[radek][i] == '~' || pole[radek][i] == 'O')
        {
            break;
        }

        if (pole[radek][i] == 'S')
        {
            return 0;
        }
    }

    for (i = radek; i >= 0; i--)
    {
        if (pole[i][sloupec] == '~' || pole[i][sloupec] == 'O')
        {
            break;
        }

        if (pole[i][sloupec] == 'S')
        {
            return 0;
        }
    }

    for (i = radek + 1; i < 10; i++)
    {
        if (pole[i][sloupec] == '~' || pole[i][sloupec] == 'O')
        {
            break;
        }

        if (pole[i][sloupec] == 'S')
        {
            return 0;
        }
    }

    return 1;
}
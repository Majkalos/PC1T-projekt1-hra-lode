#include <stdio.h>
#include <stdlib.h>
#include "ai.h"
#include "strelba.h"

int jeNeznamy(char znak)
{
    if (znak == '~' || znak == 'S')
    {
        return 1;
    }

    return 0;
}

int vPoli(int radek, int sloupec)
{
    if (radek >= 0 && radek < 10 &&
        sloupec >= 0 && sloupec < 10)
    {
        return 1;
    }

    return 0;
}

int vyberNahodne(int cilR[], int cilS[], int pocet, int* radek, int* sloupec)
{
    int vyber;

    if (pocet == 0)
    {
        return 0;
    }

    vyber = rand() % pocet;
    *radek = cilR[vyber];
    *sloupec = cilS[vyber];

    return 1;
}

int hledejCil(char pole[10][10], int* radek, int* sloupec)
{
    int smerR[4] = { -1, 1, 0, 0 };
    int smerS[4] = { 0, 0, -1, 1 };

    int cilR[400];
    int cilS[400];
    int pocet = 0;
    int i, j, k;
    int nr, ns;
    int pr, ps;

    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 10; j++)
        {
            if (pole[i][j] != 'X')
            {
                continue;
            }

            for (k = 0; k < 4; k++)
            {
                nr = i + smerR[k];
                ns = j + smerS[k];
                pr = i - smerR[k];
                ps = j - smerS[k];

                if (vPoli(nr, ns) && jeNeznamy(pole[nr][ns]) &&
                    vPoli(pr, ps) && pole[pr][ps] == 'X')
                {
                    cilR[pocet] = nr;
                    cilS[pocet] = ns;
                    pocet++;
                }
            }
        }
    }

    if (vyberNahodne(cilR, cilS, pocet, radek, sloupec))
    {
        return 1;
    }

    pocet = 0;

    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 10; j++)
        {
            if (pole[i][j] != 'X')
            {
                continue;
            }

            for (k = 0; k < 4; k++)
            {
                nr = i + smerR[k];
                ns = j + smerS[k];
                pr = i - smerR[k];
                ps = j - smerS[k];

                if (vPoli(nr, ns) && jeNeznamy(pole[nr][ns]) &&
                    !(vPoli(pr, ps) && pole[pr][ps] == 'X'))
                {
                    cilR[pocet] = nr;
                    cilS[pocet] = ns;
                    pocet++;
                }
            }
        }
    }

    return vyberNahodne(cilR, cilS, pocet, radek, sloupec);
}

int vystrelPocitace(char pole[10][10], int* radek, int* sloupec)
{
    if (!hledejCil(pole, radek, sloupec))
    {
        do
        {
            *radek = rand() % 10;
            *sloupec = rand() % 10;
        } while (!jeNeznamy(pole[*radek][*sloupec]));
    }

    if (pole[*radek][*sloupec] == 'S')
    {
        pole[*radek][*sloupec] = 'X';

        if (jePotopena(pole, *radek, *sloupec))
        {
            oznacOkoli(pole, *radek, *sloupec);
            return 2;
        }

        return 1;
    }

    pole[*radek][*sloupec] = 'O';

    return 0;
}
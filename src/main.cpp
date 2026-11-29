#include <stdio.h>
#include <windows.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#include "pole.h"
#include "lode.h"
#include "strelba.h"
#include <string.h>
#include "ai.h"

void gotoxy(int x, int y);
void Hra();
void Hra_2();
int main()
{
	srand(time(NULL));

	system("mode 120, 50");
	int volba;
	bool a = false;

	while (!a)
	{
		gotoxy(56, 1); printf("Hra-lode\n");
		gotoxy(50, 2); printf("-------------------\n");
		gotoxy(55, 4); printf("Zvol rezim:");
		gotoxy(52, 6); printf("1. Single-player \n");
		gotoxy(52, 7); printf("2. Multi-player \n");
		gotoxy(56, 9); printf("Volba: ");
		scanf("%d", &volba);

		if (volba == 1 || volba == 2)
		{
			a = true;
		}

		else
		{
			gotoxy(53, 9); printf("Zadej cislo 1-2: ");
			scanf("%d", &volba);
			a = true;
			system("cls"); //opravit
		}
	}

	switch (volba)
	{

	case 1:
		Hra();
	break;

	case 2:
		Hra_2();
	break;

	}

	return 0;
}

void Hra()
{
	char hrac[10][10];
	char pocitac[10][10];
	int volbaLodi;

	vytvorPole(hrac);
	vytvorPole(pocitac);

	printf("\n=== SINGLE PLAYER ===\n\n");

	printf("Tvoje pole:\n\n");
	vypisPole(hrac);

	printf("\n");
	printf("1. Nahodne rozmisteni lodi\n");
	printf("2. Rucni rozmisteni lodi\n");
	printf("Volba: ");
	scanf("%d", &volbaLodi);

	if (volbaLodi == 1)
	{
		nahodneRozmisteni(hrac);
	}
	else
	{
		int lode[] = { 4, 3, 3, 2, 2, 2, 1, 1, 1, 1 };
		int i;

		for (i = 0; i < 10; i++)
		{
			system("cls");

			printf("\n=== SINGLE PLAYER ===\n\n");

			printf("Aktualni pole:\n\n");
			vypisPole(hrac);

			printf("\nRozmisteni lode delky %d\n", lode[i]);

			rucniRozmisteni(hrac, lode[i]);
		}
	}

	nahodneRozmisteni(pocitac);

	system("cls");

	printf("\n=== SINGLE PLAYER ===\n\n");

	char zprava[50] = " ";
	char zpravaPC[50] = " ";
	int vysledek;
	int vysledekPocitace;
	int radekPC;
	int sloupecPC;

	while (1)
	{
		system("cls");

		printf("\n=== SINGLE PLAYER ===\n\n");

		vypisDvePole(hrac, pocitac);
		printf("\nTvuj posledni tah:     %s\n", zprava);
		printf("Posledni tah pocitace: %s\n", zpravaPC);

		printf("\nJsi na tahu:\n");

		vysledek = vystrel(pocitac);

		switch (vysledek)
		{
		case 2:
			strcpy(zprava, "Lod potopena!");
			break;
		case 1:
			strcpy(zprava, "Zasah!");
			break;
		default:
			strcpy(zprava, "Minul jsi!");
			break;
		}

		if (!zbylyLode(pocitac))
		{
			system("cls");

			printf("\n=== HRA LODE ===\n\n");

			vypisDvePole(hrac, pocitac);
			printf("\nTvuj posledni tah: %s\n", zprava);

			printf("\nVyhral jsi!\n");

			break;
		}

		vysledekPocitace = vystrelPocitace(hrac, &radekPC, &sloupecPC);

		switch (vysledekPocitace)
		{
		case 2:
			sprintf(zpravaPC, "%c%d - Lod potopena!", 'A' + sloupecPC, radekPC + 1);
			break;
		case 1:
			sprintf(zpravaPC, "%c%d - Zasah!", 'A' + sloupecPC, radekPC + 1);
			break;
		default:
			sprintf(zpravaPC, "%c%d - Minul.", 'A' + sloupecPC, radekPC + 1);
			break;
		}

		if (!zbylyLode(hrac))
		{
			system("cls");

			printf("\n=== HRA LODE ===\n\n");

			vypisDvePole(hrac, pocitac);
			printf("\nPosledni tah pocitace: %s\n", zpravaPC);

			printf("\nPocitac vyhral!\n");

			break;
		}
	}
}
void Hra_2()
{
	printf("Multi-Player");
}
void gotoxy(int x, int y)
{
	COORD coord;
	coord.X = x;
	coord.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}
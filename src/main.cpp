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
#include <conio.h>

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
	char hrac1[10][10];
	char hrac2[10][10];
	int volbaLodi;
	int lode[] = { 4, 3, 3, 2, 2, 2, 1, 1, 1, 1 };
	int i;

	vytvorPole(hrac1);
	vytvorPole(hrac2);

	system("cls");
	printf("\n=== MULTI PLAYER - HRAC 1 ===\n\n");

	printf("Tvoje pole:\n\n");
	vypisPole(hrac1);

	printf("\n1. Nahodne rozmisteni lodi\n");
	printf("2. Rucni rozmisteni lodi\n");
	printf("Volba: ");
	scanf("%d", &volbaLodi);

	if (volbaLodi == 1)
	{
		nahodneRozmisteni(hrac1);
	}
	else
	{
		for (i = 0; i < 10; i++)
		{
			system("cls");

			printf("\n=== MULTI PLAYER - HRAC 1 ===\n\n");

			printf("Aktualni pole:\n\n");
			vypisPole(hrac1);

			printf("\nRozmisteni lode delky %d\n", lode[i]);

			rucniRozmisteni(hrac1, lode[i]);
		}
	}

	system("cls");
	printf("\n=== MULTI PLAYER ===\n\n");
	printf("Hrac 1 ma rozmistene lode.\n");
	printf("Nyni bude rozmistovat lode Hrac 2. Stiskni libovolnou klavesu...\n");
	_getch();

	system("cls");
	printf("\n=== MULTI PLAYER - HRAC 2 ===\n\n");

	printf("Tvoje pole:\n\n");
	vypisPole(hrac2);

	printf("\n1. Nahodne rozmisteni lodi\n");
	printf("2. Rucni rozmisteni lodi\n");
	printf("Volba: ");
	scanf("%d", &volbaLodi);

	if (volbaLodi == 1)
	{
		nahodneRozmisteni(hrac2);
	}
	else
	{
		for (i = 0; i < 10; i++)
		{
			system("cls");

			printf("\n=== MULTI PLAYER - HRAC 2 ===\n\n");

			printf("Aktualni pole:\n\n");
			vypisPole(hrac2);

			printf("\nRozmisteni lode delky %d\n", lode[i]);

			rucniRozmisteni(hrac2, lode[i]);
		}
	}

	char zprava1[50] = " ";
	char zprava2[50] = " ";
	char zpravaSouper1[50] = " ";
	char zpravaSouper2[50] = " ";
	int vysledek;

	while (1)
	{
		system("cls");
		printf("\n=== MULTI PLAYER ===\n\n");
		printf("Na tahu je Hrac 1. Stiskni libovolnou klavesu...\n");
		_getch();

		system("cls");
		printf("\n=== MULTI PLAYER - HRAC 1 ===\n\n");

		vypisDvePoleHracu(hrac1, hrac2);
		printf("\nTvuj posledni tah:    %s\n", zprava1);
		printf("Posledni tah soupere: %s\n", zpravaSouper2);

		printf("\nJsi na tahu:\n");

		vysledek = vystrel(hrac2);

		switch (vysledek)
		{
		case 2:
			strcpy(zprava1, "Lod potopena!");
			strcpy(zpravaSouper1, "Lod potopena!");
			break;
		case 1:
			strcpy(zprava1, "Zasah!");
			strcpy(zpravaSouper1, "Zasah!");
			break;
		default:
			strcpy(zprava1, "Minul jsi!");
			strcpy(zpravaSouper1, "Minul!");
			break;
		}

		if (!zbylyLode(hrac2))
		{
			system("cls");

			printf("\n=== HRA LODE ===\n\n");

			vypisDvePoleHracu(hrac1, hrac2);
			printf("\nTvuj posledni tah: %s\n", zprava1);

			printf("\nVyhral Hrac 1!\n");

			break;
		}

		system("cls");
		printf("\n=== MULTI PLAYER ===\n\n");
		printf("Na tahu je Hrac 2. Stiskni libovolnou klavesu...\n");
		_getch();s

		system("cls");
		printf("\n=== MULTI PLAYER - HRAC 2 ===\n\n");

		vypisDvePoleHracu(hrac2, hrac1);
		printf("\nTvuj posledni tah:    %s\n", zprava2);
		printf("Posledni tah soupere: %s\n", zpravaSouper1);

		printf("\nJsi na tahu:\n");

		vysledek = vystrel(hrac1);

		switch (vysledek)
		{
		case 2:
			strcpy(zprava2, "Lod potopena!");
			strcpy(zpravaSouper2, "Lod potopena!");
			break;
		case 1:
			strcpy(zprava2, "Zasah!");
			strcpy(zpravaSouper2, "Zasah!");
			break;
		default:
			strcpy(zprava2, "Minul jsi!");
			strcpy(zpravaSouper2, "Minul!");
			break;
		}

		if (!zbylyLode(hrac1))
		{
			system("cls");

			printf("\n=== HRA LODE ===\n\n");

			vypisDvePoleHracu(hrac2, hrac1);
			printf("\nTvuj posledni tah: %s\n", zprava2);

			printf("\nVyhral Hrac 2!\n");

			break;
		}
	}
}

void gotoxy(int x, int y)
{
	COORD coord;
	coord.X = x;
	coord.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}
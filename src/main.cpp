#include <stdio.h>
#include <windows.h>

using namespace std;

void gotoxy(int x, int y);
void Hra();
void Hra_2();

int main()
{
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
	printf("Single-Player");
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
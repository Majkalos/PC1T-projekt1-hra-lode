#pragma once
#ifndef STRELBA_H
#define STRELBA_H

int vystrel(char pole[10][10]);
int zbylyLode(char pole[10][10]);
int jePotopena(char pole[10][10], int radek, int sloupec);
void oznacOkoli(char pole[10][10], int radek, int sloupec);

#endif
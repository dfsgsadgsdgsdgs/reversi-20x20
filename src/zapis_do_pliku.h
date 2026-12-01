#ifndef ZAPIS_DO_PLIKU_H
#define ZAPIS_DO_PLIKU_H

#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <string>
using namespace std;

void log(const string& komunikat, const string& nick);//funkcja od zapisywania logow z gry
void inicjuj_pomiary();//tworzy plik CSV od nowa z naglowkiem
void zapisz_pomiary(int glebokosc, int zajete_pola, double czas_ms);//dopisuje wiersz danych do CSV
#endif // ZAPIS_DO_PLIKU_H

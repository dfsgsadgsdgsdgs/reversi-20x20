#ifndef gra_h
#define gra_h




#include <iostream>
#include <string>
#include "plansza.h"
#include "Gracz.h"

using namespace std;



int czy_koniec(plansza& tab, string& gra,Gracz* gracze,int n);//funkcja do sprawdzana konca/ruchow

string gra(Gracz** gracze, int wyswietlaj = 1);

#endif // plansza_h


#include <string>
#include <iostream>
#include <limits>  
#include "Gracz.h"
#include "gra.h"

using namespace std;



Gracz::Gracz(const string& nazwaGracza, const string& kolorGracza, int pionki) : nazwa(nazwaGracza), kolor(kolorGracza), pionki(pionki), y(0), x('a') {}


    const string& Gracz::pobierzNazwe() const { return nazwa; }
    const string& Gracz::pobierzKolor() const { return kolor; }
    int Gracz::pobierzpionki()  { return pionki; }
    void Gracz::set_pionki(int n)  { pionki+=n; }



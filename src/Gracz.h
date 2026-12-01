#ifndef GRACZ_H
#define GRACZ_H

#include <string>

#include <iostream>

class plansza;

using namespace std;


class Gracz {
protected:
    string nazwa;
    string kolor;
    int pionki;
    int y ;
    char x;
public:
    Gracz(const string& nazwaGracza, const string& kolorGracza, int pionki);

    virtual ~Gracz() = default;

    virtual int pobierzRuch(plansza& tab, string& gra, Gracz* gracze)=0;

    const string& pobierzNazwe() const;
    const string& pobierzKolor() const;
    int pobierzpionki();

    void set_pionki(int n);
};

#endif // GRACZ_H

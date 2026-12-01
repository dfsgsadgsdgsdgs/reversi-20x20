#ifndef PLANSZA_H
#define PLANSZA_H

#include <string>
#include "Gracz.h"
#define roz 20

using namespace std;

class Gracz;


class plansza {
private:
    string plan[roz][roz];
public:
    plansza();
    void wypisz() const;
    int wykonaj_ruch(int n, char a, int y, plansza& tab, const string& kol, Gracz* gracze);// wykonanie ruchu w zaleznosci od n - sprawdzenie albo wykonanie ruchu
    const string& get_plansza(int x, int y) const;
    void set_plansza(int x, int y, const string& kol);
};
int sprawdz_czy_mozna(int n, int x1, int y1, int x, int y, plansza& tab, const string& kol);// sprawdzanie mozliwych ruchow i zaleznie od n - wykonanie ich
void zamiana(int x, int y, int dx, int dy, int ile_przeciwnik, plansza& tab, const string& szukana);//zmiana okreslonych pol na okreslone pionki
    
#endif // PLANSZA_H

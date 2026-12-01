#ifndef PC_H
#define PC_H

#include "Gracz.h"
class PC : public Gracz {
private:
    int glebokosc_minimax;//glebokosc przeszukiwania drzewa minimax
public:
    PC(const string& nazwaGracza, const string& kolorGracza, int pionki, int glebokosc = 3): Gracz(nazwaGracza, kolorGracza, pionki), glebokosc_minimax(glebokosc) {}
    int pobierzRuch(plansza& tab, string& gra, Gracz* gracze) override;

};
int ocenPozycje(plansza& tab, const string& kolor);
int minimax(plansza tab, int glebokosc, bool czyMax, const string& kolorAI, const string& kolorPrzeciwnik, int alfa, int beta);
#endif // PC_H
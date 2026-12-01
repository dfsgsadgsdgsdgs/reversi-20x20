#ifndef CZLOWIEK_H
#define CZLOWIEK_H

#include "Gracz.h"

class Czlowiek : public Gracz {
public:
    using Gracz::Gracz;
    int pobierzRuch(plansza& tab, string& gra, Gracz* gracze) override;

};

#endif // CZLOWIEK_H

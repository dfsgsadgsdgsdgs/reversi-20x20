#include "czlowiek.h"
#include "plansza.h"
#include <limits>
#include <iostream>

using namespace std;

int Czlowiek::pobierzRuch(plansza& tab, string& gra,Gracz *gracze  ) {
    int tmp;
    while (true) {
        cout << "Podaj gdzie sie chcesz ruszyc(np. a 4): ";
        if (!(cin >> x >> y)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Podales zle dane" << endl;
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (x < 'a' || x >= 'a' + roz || y < 1 || y > roz) {
            cout << "Podales zle dane" << endl;
            continue;
        }

        tmp = tab.wykonaj_ruch(1, x, y, tab, gra,gracze);
        if (tmp == 0) {
            cout << "Podales zle dane" << endl;
            continue;
        }
        return tmp;
    }
}
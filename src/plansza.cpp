#include <iostream>
#include <string>
#include <cstdlib>   
#include <ctime>  
#include "plansza.h"
#include "zapis_do_pliku.h"
#include "Gracz.h"
#include "PC.h"
#include "czlowiek.h"
#define czarn "\033[31m0\033[0m"//kolor czerwony(czarny)

using namespace std;

plansza::plansza() {//generowanie planszy
    for (int i = 0; i < roz; ++i)
        for (int j = 0; j < roz; ++j)
            plan[i][j] = " ";
    plan[roz/2][roz/2] = czarn;
    plan[roz/2][roz/2-1] = "O";
    plan[roz/2-1][roz/2] = "O";
    plan[roz/2-1][roz/2-1] = czarn;
}

void zamiana(int x, int y, int dx, int dy, int ile_przeciwnik, plansza& tab, const string& szukana) {//zmiana okreslonych pol na okreslone pionki
    
            for (int i = 0; i < ile_przeciwnik; i++) {
                x += dx;
                y += dy;
                tab.set_plansza(x, y, szukana);
            }
            }

int sprawdz_czy_mozna(int n, int x1, int y1, int x, int y, plansza& tab, const string& kol) {// sprawdzanie mozliwych ruchow i zaleznie od n - wykonanie ich
    int dx = x1-x;
    int dy =y1-y;
    int ile_przeciwnik = 0;
    if (x < 0 || x >= roz || y < 0 || y >= roz || x1 < 0 || x1 >= roz || y1 < 0 || y1 >= roz) {
        return ile_przeciwnik;
    }
    else
    {
        string szukana;
        if (kol == "czerwone") szukana = "O";
        else             szukana = czarn;

        while (x1 >= 0 && x1 < roz && y1 >= 0 && y1 < roz && tab.get_plansza(x1,y1)== szukana) {
            x1 += dx;
            y1 += dy;
            ++ile_przeciwnik;
        }
        if (szukana == "O") szukana = czarn;
        else             szukana = "O";
        if (x1 >= 0 && x1 < roz && y1 >= 0 && y1 < roz && tab.get_plansza(x1, y1) == szukana && ile_przeciwnik != 0) {
            if (n == 1) {
                zamiana(x, y, dx, dy, ile_przeciwnik, tab, szukana);
           
                return ile_przeciwnik;
            }
            else return ile_przeciwnik;

        }

        
    }
    return 0;
    }
const string& plansza::get_plansza(int x, int y) const {
    return plan[x][y];
}
void plansza::set_plansza(int x, int y, const string& kol) {
    plan[x][y] = kol;
}
int plansza::wykonaj_ruch(int n, char a, int y, plansza& tab, const string& kol, Gracz* gracze) {// wykonanie ruchu w zaleznosci od n - sprawdzenie albo wykonanie ruchu
    int czy=0;
    y--;
    int x = a - 'a';
    if (x < 0 || x >= roz || y < 0 || y >= roz || tab.get_plansza(x, y) != " ") {
        return 0;
    }
    else {//sprawdzenie kazdego kierunku bicia
        czy= czy+ sprawdz_czy_mozna(n,x + 1, y, x, y, tab, kol);
        czy = czy + sprawdz_czy_mozna(n,x + 1, y + 1, x, y, tab, kol);
        czy = czy + sprawdz_czy_mozna(n,x, y + 1, x, y, tab, kol);
        czy = czy + sprawdz_czy_mozna(n,x - 1, y, x, y, tab, kol);
        czy = czy + sprawdz_czy_mozna(n,x + 1, y - 1, x, y, tab, kol);
        czy = czy + sprawdz_czy_mozna(n,x, y - 1, x, y, tab, kol);
        czy = czy + sprawdz_czy_mozna(n,x - 1, y - 1, x, y, tab, kol);
        czy = czy + sprawdz_czy_mozna(n,x - 1, y + 1, x, y, tab, kol);
    }
    if (n == 1) {
        if (czy != 0) {
            czy++;
            string szukana;
            if (kol == "czerwone") szukana = czarn;
            else             szukana = "O";
            tab.set_plansza(x, y, szukana);
           
            // Logowanie tylko gdy gracz != nullptr (nie przy symulacji alfa-beta)
            if (gracze != nullptr) {
                log("Gracz " + gracze->pobierzNazwe() + " wykonal ruch na " + string(1, a) + " " + to_string(y + 1), gracze->pobierzNazwe());
                log("Gracz " + gracze->pobierzNazwe() + " wykonal ruch na " + string(1, a) + " " + to_string(y + 1), "przebieg-programu");
            }
            return czy;
        }
        else {
            return 0;
        }
    }
    else {
        if (czy != 0)return czy;
        return 0;
    }

}
void plansza::wypisz() const {
    cout << "   ";
    for (int j = 0; j < roz; ++j)
        cout << "  " << char('a' + j) << ' ';
    cout << "\n   ";
    for (int j = 0; j < roz; ++j)
        cout << "----";
    cout << "-\n";

    for (int i = roz - 1; i >= 0; --i) {
        cout << i + 1 << "  ";
        for (int j = 0; j < roz; ++j)
            cout << "| " << plan[j][i] << ' ';
        cout << "|" << i + 1 << "\n";

        cout << "   ";
        for (int j = 0; j < roz; ++j)
            cout << "----";
        cout << "-\n";
    }

    cout << "   ";
    for (int j = 0; j < roz; ++j)
        cout << "  " << char('a' + j) << ' ';
    cout << "\n";
}
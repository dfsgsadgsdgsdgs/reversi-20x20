#include <iostream>
#include <string> 
#include "plansza.h"
#include "gra.h"
#include "Gracz.h"
#include "czlowiek.h"
#include "PC.h"
#include "zapis_do_pliku.h"


int czy_koniec(plansza &tab , string &gra, Gracz *gracze,int n) {//funkcja do sprawdzana konca/ruchow
	int tab1[roz * roz][3]= { {0,0,0} };//tablica bic
	int tmp = 0;//licznik ile mozna zbic
	int licza;//liczenie bic
	if (gra == "biale" || gra == "czerwone") {
		for (char r = 'a'; r < 'a' + roz; ++r) {//sprawdzanie bicia dla gracza
			for (int c = 0; c < roz; ++c) {
				licza = tab.wykonaj_ruch(0, r, c + 1, tab, gra,gracze);
				if (licza) {
					if (n == 1) {
						tab1[tmp][2]=licza;
						tab1[tmp][0] = r - 'a';
						tab1[tmp][1] = c+1;
						tmp++;
					}
					else return false;//jest ruch
				}
			}
		}
		if (n == 1) {//bicie przy pomocy algorytmu typu "greedy"
			if (tmp == 0) return true; // brak ruchow
			licza = tab1[0][2];
			int min = 0;
			for (int i = 1; i < tmp; i++) {
				if (licza != tab1[i][2])min=1;
			}
			if (min == 1) {
				for (int i = 1; i < tmp; i++) {
					if (tab1[i][2] > licza){
						licza = tab1[i][2]; min = i;
				}
				}
			}
			else { min = rand() % tmp; }
			
			return tab.wykonaj_ruch(1, tab1[min][0] + 'a', tab1[min][1], tab, gra,gracze);;
		}
	}
	else {//sprawdzenie czy ktokolwiek ma ruch
		gra = "biale";
		for (char r = 'a'; r < 'a' + roz; ++r) {
			for (int c = 0; c < roz; ++c) {
				if (tab.wykonaj_ruch(0, r, c + 1, tab, gra,gracze)) {
					return false;//jest ruch
				}
			}
		}
		gra = "czerwone";

		for (char r = 'a'; r < 'a' + roz; ++r) {
			for (int c = 0; c < roz; ++c) {
				if (tab.wykonaj_ruch(0, r, c + 1, tab, gra,gracze)) {
					return false;//jest ruch
				}
			}
		}
	}
	return true;//nie ma ruchu
			
}

string gra(Gracz** gracze, int wyswietlaj) {
	plansza tab;//tworzenie planszy
	log("Utworzono plansze", "przebieg-programu");

	log("Gracz dolaczyl do gry", gracze[1]->pobierzNazwe());
	log("Gracz dolaczyl do gry", gracze[0]->pobierzNazwe());
	if (wyswietlaj) tab.wypisz();
	log("Wypisano plansze", "przebieg-programu");

	string gra = "biale";//jaki kolo gra
	int tmp1=0;//licznik pionkow postawionych
	while (true){
		string tmp = "gra";//zmienna pomocnicza

		// sprawdzenie czy ktokolwiek ma ruch (symulacja bez gracza)
		if (czy_koniec(tab, tmp, nullptr, 0)) {//sprawdzenie czy nie ma zadnego ruchu
			log("Nie ma zadnego mozliwego ruchu", "przebieg-programu");
			break;
		}
		else if (czy_koniec(tab, gra, gra == "biale" ? gracze[0] : gracze[1],0)) {//sprawdzenie czy Gracz nie ma ruchu
			log("Gracz " + (gra == "biale" ? gracze[0]->pobierzNazwe() : gracze[1]->pobierzNazwe()) + " nie ma ruchu", "przebieg-programu");
			if (gra == "biale")gra = "czerwone";
			else gra = "biale";

			
			}
		if (gra == "biale") {//wykonanie ruchu bialy
			if (wyswietlaj) cout << endl << "Gra gracz " << gracze[0]->pobierzNazwe()<<" z kolorem: "<< gra << endl;//info
			tmp1=gracze[0]->pobierzRuch(tab, gra,gracze[0]);
			gracze[0]->set_pionki(-tmp1);//redukcja pionkow
			gracze[1]->set_pionki(tmp1-1);//dodanie pionkow
		}
		else if (gra == "czerwone") {
			if (wyswietlaj) cout << endl << "Gra gracz " << gracze[1]->pobierzNazwe() << " z kolorem: " << gra << endl;//info
			tmp1= gracze[1]->pobierzRuch(tab, gra, gracze[1]);
			gracze[0]->set_pionki(tmp1 -1);//dodanie pionkow
			gracze[1]->set_pionki(-tmp1);//redukcja pionkow

			
			
		}
		
		
			if (gra == "biale") {//zmiana gracza
				gra = "czerwone";
			}
			else {
				gra = "biale";
			}
	if (wyswietlaj) tab.wypisz();
	}
	if (gracze[0]->pobierzpionki() < gracze[1]->pobierzpionki()) {//przekazanie i sprawdzenie wygranego

		log("Przegrana", gracze[1]->pobierzNazwe());
		log("Wygrana", gracze[0]->pobierzNazwe());
		return "wygranego gracza " + gracze[0]->pobierzNazwe() + " jako \"Bialy\"!!!";
	}
	else if (gracze[0]->pobierzpionki() > gracze[1]->pobierzpionki()) {

		log("Przegrana", gracze[0]->pobierzNazwe());
		log("Wygrana", gracze[1]->pobierzNazwe());
		return "wygranego gracza " + gracze[1]->pobierzNazwe() + " jako \"Czerwony\"!!!";
	}
	else {
		log("Remis", gracze[0]->pobierzNazwe());
		log("Remis", gracze[1]->pobierzNazwe());
		return "Remis";
	}
	
}

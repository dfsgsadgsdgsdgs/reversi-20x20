#include "PC.h"
#include "gra.h"
#include "zapis_do_pliku.h"

using namespace std;

int ocenPozycje(plansza& tab, const string& kolorAI) {
	int score = 0;
	string symbolAI = (kolorAI == "biale") ? "O" : "\033[31m0\033[0m";
	for (int i = 0; i < roz; i++) {
		for (int j = 0; j < roz; j++) {
			const string& pole = tab.get_plansza(i, j);
			
			if (pole == " ") continue;
			if ((i == 0 || i == (roz - 1)) && (j == 0 || j == (roz - 1))) {// Róg
				score += (symbolAI == pole ) ? 50 : -50;
			}
			else if (i == 0 || i == (roz - 1) || j == 0 || j == (roz - 1)) {// Krawedz
				score += (symbolAI == pole ) ? 5 : -5;
			}
			else {// Inne pola
				score += (symbolAI == pole) ? 1 : -1;
			}
			
		}
	}
	return score;
}

int minimax(plansza tab, int glebokosc, bool czyMax, const string& kolorAI, const string& kolorPrzeciwnik, int alfa, int beta) {
	if (glebokosc == 0) {
		return ocenPozycje(tab, kolorAI);
	}
	string aktualnyKolor = czyMax ? kolorAI : kolorPrzeciwnik;
	int tab1[roz * roz][3] = { {0,0,0} };
	int tmp = 0;
	int licza;
	bool ruch_dostepny = false;
	for (char r = 'a'; r < 'a' + roz; ++r) {
		for (int c = 0; c < roz; ++c) {
			licza = tab.wykonaj_ruch(0, r, c + 1, tab, aktualnyKolor, nullptr);
			if (licza) {
				tab1[tmp][2] = licza;
				tab1[tmp][0] = r - 'a';
				tab1[tmp][1] = c + 1;
				tmp++;
				ruch_dostepny = true;
			}
		}
	}
	if (!ruch_dostepny) {
		// brak ruchu dla aktualnego gracza -> sprawdz czy przeciwnik ma ruch
		string drugiKolor = czyMax ? kolorPrzeciwnik : kolorAI;
		bool przeciwnikMaRuch = false;
		for (char r = 'a'; r < 'a' + roz && !przeciwnikMaRuch; ++r) {
			for (int c = 0; c < roz; ++c) {
				if (tab.wykonaj_ruch(0, r, c + 1, tab, drugiKolor, nullptr)) { przeciwnikMaRuch = true; break; }
			}
		}
		if (!przeciwnikMaRuch) {
			return ocenPozycje(tab, kolorAI);
		}
		// przekaz ture w minimaxie
		return minimax(tab, glebokosc - 1, !czyMax, kolorAI, kolorPrzeciwnik, alfa, beta);
	}
	if (czyMax) {
		for (int i = 0; i < tmp; i++) {
			plansza kopia_planszy = tab;
			kopia_planszy.wykonaj_ruch(1, tab1[i][0] + 'a', tab1[i][1], kopia_planszy, aktualnyKolor, nullptr);
			int wartosc = minimax(kopia_planszy, glebokosc - 1, false, kolorAI, kolorPrzeciwnik, alfa, beta);
			if (wartosc > alfa) {
				alfa = wartosc;
			}
			if (beta <= alfa) break;
		}
		return alfa;
	}
	else {
		for (int i = 0; i < tmp; i++) {
			plansza kopia_planszy = tab;
			kopia_planszy.wykonaj_ruch(1, tab1[i][0] + 'a', tab1[i][1], kopia_planszy, aktualnyKolor, nullptr);
			int wartosc = minimax(kopia_planszy, glebokosc - 1, true, kolorAI, kolorPrzeciwnik, alfa, beta);
			if (wartosc < beta) {
				beta = wartosc;
			}
			if (beta <= alfa) break;
		}
		return beta;
	}
}

int PC::pobierzRuch(plansza& tab, string& gra, Gracz* gracze) {
	int tab1[roz * roz][3] = { {0,0,0} };
	int tmp = 0;
	int licza;
	// znajdz mozliwe ruchy
	for (char r = 'a'; r < 'a' + roz; ++r) {
		for (int c = 0; c < roz; ++c) {
			licza = tab.wykonaj_ruch(0, r, c + 1, tab, gra, nullptr);
			if (licza) {
				tab1[tmp][0] = r - 'a';
				tab1[tmp][1] = c + 1;
				tmp++;
			}
		}
	}
	if (tmp == 0) return 0; // brak ruchow
	string kolorPrzeciwnik = (gra == "biale") ? "czerwone" : "biale";
	int najlepszyIndex = 0;
	int najlepszaWartosc = -999999;

	clock_t start = clock();//start pomiaru czasu decyzji

	for (int i = 0; i < tmp; i++) {
		plansza kopia_planszy = tab;
		kopia_planszy.wykonaj_ruch(1, tab1[i][0] + 'a', tab1[i][1], kopia_planszy, gra, nullptr);
		int wartosc = minimax(kopia_planszy, glebokosc_minimax, false, gra, kolorPrzeciwnik, -999999, 999999);
		if (wartosc > najlepszaWartosc) {
			najlepszaWartosc = wartosc;
			najlepszyIndex = i;
		}
	}

	double czas_ms = (double)(clock() - start) / CLOCKS_PER_SEC * 1000.0;//obliczenie czasu w ms

	//zliczenie zajętych pol (os X wykresu)
	int zajete = 0;
	for (int i = 0; i < roz; i++)
		for (int j = 0; j < roz; j++)
			if (tab.get_plansza(i, j) != " ") zajete++;

	zapisz_pomiary(glebokosc_minimax, zajete, czas_ms);//zapis do CSV

	// wykonaj najlepszy ruch
	return tab.wykonaj_ruch(1, tab1[najlepszyIndex][0] + 'a', tab1[najlepszyIndex][1], tab, gra, gracze);
}

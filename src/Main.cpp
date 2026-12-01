#include "gra.h"
#include "PC.h"
#include "czlowiek.h"
#include "zapis_do_pliku.h"
#include <iostream>
#include <cstdlib>
#include <ctime>  
#include <limits>
#include <fstream>
void info() {
	cout << "Witaj w grze reversi";
	string n;//zmienna do odpowiedzi
	while (true) {//wybor czy gracz chce uslyszec zasady
		cout << endl << "Jezeli chcesz poznac zasady napisz \"tak\", jezeli nie \"kontynuuj\": ";
		getline(cin, n);
		bool zawieraSpacje = false;
		for (char c : n) {
			if (c == ' ') {
				zawieraSpacje = true;
				break;
			}
		}
		if (zawieraSpacje) {
			cout << "Podano zle dane" << endl;
			continue;
		}
		if (n == "tak" || n == "Tak") {
			cout << "Gra rozgrywana na planszy " << roz << "x" << roz << " pol.\n\n";
			cout << R"(
Kazdy z dwoch graczy ma do dyspozycji pionki: jeden koloru bialego, drugi czarnego.

Poczatkowo na planszy znajduja sie po dwa pionki kazdego z graczy, ulozone jak na ponizszym obrazku.

  
Gracze ukladaja na przemian pionki wlasnego koloru na wolnych polach planszy do momentu, az plansza zostanie calkowicie zapelniona lub zaden z graczy nie bedzie mogl wykonac dozwolonego ruchu.

Pionek mozna ulozyc jedynie w takim miejscu, z ktorego mozna zbic co najmniej jeden pionek przeciwnika.

Pionek jest zbijany, gdy znajdzie sie pomiedzy dwoma pionkami przeciwnego koloru w jednej linii (poziomej, pionowej lub ukosnej).

Przyklad dozwolonego ruchu i przejecie pionkow:

  

W jednym ruchu mozna przejmowac pionki na wiecej niz jednej linii. Na przyklad:

  

Jesli gracz nie moze wykonac dozwolonego ruchu, traci automatycznie kolejke.

Wygrywa ten z graczy, ktorego wieksza liczba pionkow znajduje sie na planszy po zakonczeniu gry; jesli liczba pionkow graczy jest jednakowa, nastepuje remis.
)" << endl;
			break;
		}
		else break;
	}
}



//funkcja ktora pobiera dane od gracza i tworzy obiekty graczy dla danego trybu
void rozpocznij_gre(int tryb, Gracz** gracze) {
	string nick;
	string kolor = "bialy";

	if (tryb == 2) {//gra z komputerem
		while (true) {//sprawdzenie poprawnosci i pobranie danych - nick
			cout << "Jaki chcesz miec nick (bez spacji)?: ";
			getline(cin, nick);
			if (nick.empty()) {
				cout << "Nick nie moze byc pusty.\n";
				continue;
			}
			bool zawieraSpacje = false;
			for (char c : nick) {
				if (c == ' ') {
					zawieraSpacje = true;
					break;
				}
			}
			if (zawieraSpacje) {
				cout << "Nick nie moze zawierac spacji. Sprobuj ponownie.\n";
				continue;
			}
			break;
		}
		log("Podano nick \""+nick+"\"", "przebieg-programu");
		do {//sprawdzenie poprawnosci i pobranie danych - kolor
			if (kolor != "bialy" && kolor != "Bialy" && kolor != "biale" && kolor != "1" && kolor != "2" && kolor != "Biale" && kolor != "Czerwone" && kolor != "czerwone" && kolor != "czerwony" && kolor != "Czerwony") {
				cout << "Podano zle dane" << endl;
			}
			while (true) {
				cout << "Jaki chcesz miec kolor(bialy/czerwony)?: ";
				getline(cin, kolor);
				if (kolor.empty()) {
					cout << "Kolor nie moze byc pusty.\n";
					continue;
				}
				bool zawieraSpacje = false;
				for (char c : kolor) {
					if (c == ' ') {
						zawieraSpacje = true;
						break;
					}
				}
				if (zawieraSpacje) {
					cout << "Kolor nie moze zawierac spacji. Sprobuj ponownie.\n";
					continue;
				}
				break;
			}
		} while (kolor != "bialy" && kolor != "Bialy" && kolor != "biale" && kolor != "Biale" && kolor != "czerwone" && kolor != "Czerwone" && kolor != "czerwony" && kolor != "Czerwony" && kolor != "1" && kolor != "2");
		log("Wybranie koloru "+kolor, "przebieg-programu");
		if (kolor == "czerwone" || kolor == "Czerwone" || kolor == "czerwony" || kolor == "Czerwony" ||kolor == "2") {
			kolor = "czerwone";
		}
		else {
			kolor = "biale";
		}
		if (kolor == "biale") {
			gracze[0] = new Czlowiek(nick, kolor, roz * roz / 2 - 2);
		}
		else {
			gracze[1] = new Czlowiek(nick, kolor, roz * roz / 2 - 2);
		}//tworzenie gracza
		if (kolor == "czerwone" || kolor == "Czerwone" || kolor == "czerwony" || kolor == "Czerwony" || kolor == "2") {
			kolor = "biale";
		}
		else {
			kolor = "czerwone";
		}
		if (kolor == "biale") {
			gracze[0] = new PC("Komputer", kolor, roz * roz / 2 - 2);
		}
		else {
			gracze[1] = new PC("Komputer", kolor, roz * roz / 2 - 2);
		}//tworzenie komputera
	}
	else if (tryb == 1) {//gra we 2 osoby
		while (true) {//sprawdzenie poprawnosci i pobranie danych - nick
			cout << "Jaki chcesz miec nick (bez spacji)?: ";
			getline(cin, nick);
			if (nick.empty()) {
				cout << "Nick nie moze byc pusty.\n";
				continue;
			}
			bool zawieraSpacje = false;
			for (char c : nick) {
				if (c == ' ') {
					zawieraSpacje = true;
					break;
				}
			}
			if (zawieraSpacje) {
				cout << "Nick nie moze zawierac spacji. Sprobuj ponownie.\n";
				continue;
			}
			break;
		}
		log("Podano nick \"" + nick + "\"", "przebieg-programu");
		do {//sprawdzenie poprawnosci i pobranie danych - kolor
			if (kolor != "bialy" && kolor != "Bialy" && kolor != "biale" && kolor != "1" && kolor != "2" && kolor != "Biale" && kolor != "Czerwone" && kolor != "czerwone" && kolor != "czerwony" && kolor != "Czerwony") {
				cout << "Podano zle dane" << endl;
			}
			while (true) {
				cout << "Jaki chcesz miec kolor(bialy/czerwony)?: ";
				getline(cin, kolor);
				if (kolor.empty()) {
					cout << "Kolor nie moze byc pusty.\n";
					continue;
				}
				bool zawieraSpacje = false;
				for (char c : kolor) {
					if (c == ' ') {
						zawieraSpacje = true;
						break;
					}
				}
				if (zawieraSpacje) {
					cout << "Kolor nie moze zawierac spacji. Sprobuj ponownie.\n";
					continue;
				}
				break;
			}
		} while (kolor != "bialy" && kolor != "Bialy" && kolor != "biale" && kolor != "Biale" && kolor != "czerwone" && kolor != "Czerwone" && kolor != "czerwony" && kolor != "Czerwony" && kolor != "1" && kolor != "2");
		if (kolor == "czerwone" || kolor == "Czerwone" || kolor == "czerwony" || kolor == "Czerwony" || kolor == "2") {
			kolor = "czerwone";
		}
		else {
			kolor = "biale";
		}
		if (kolor == "biale") {
			gracze[0] = new Czlowiek(nick, kolor, roz * roz / 2 - 2);
		}
		else {
			gracze[1] = new Czlowiek(nick, kolor, roz * roz / 2 - 2);
		}//tworzenie gracza
		if (kolor == "czerwone" || kolor == "Czerwone" || kolor == "czerwony" || kolor == "Czerwony" || kolor == "2") {
			kolor = "biale";
		}
		else {
			kolor = "czerwone";
		}
		while (true) {//sprawdzenie poprawnosci i pobranie danych - nick
			cout << "Jaki chcesz miec nick (bez spacji)?: ";
			getline(cin, nick);
			if (nick.empty()) {
				cout << "Nick nie moze byc pusty.\n";
				continue;
			}
			bool zawieraSpacje = false;
			for (char c : nick) {
				if (c == ' ') {
					zawieraSpacje = true;
					break;
				}
			}
			if (zawieraSpacje) {
				cout << "Nick nie moze zawierac spacji. Sprobuj ponownie.\n";
				continue;
			}
			break;
		}
		log("Podano nick \"" + nick + "\"", "przebieg-programu");
		if (kolor == "biale") {
			gracze[0] = new Czlowiek(nick, kolor, roz * roz / 2 - 2);
		}
		else {
			gracze[1] = new Czlowiek(nick, kolor, roz * roz / 2 - 2);
		}//tworzenie gracza
	}
}

//funkcja przeprowadzajaca testy wydajnosci ai dla roznych glebokosci minimax(1-n)
void przeprowadz_testy(int n) {
	cout << "Rozpoczynam testy wydajnosci (glebokosc 1 do " << n << ")..." << endl;
	cout << "Wyniki beda zapisane do pliku pomiary_czasu.csv" << endl << endl;

	inicjuj_pomiary();//tworzy plik CSV od nowa z naglowkiem (czysci poprzednie dane)

	for (int gl = 1; gl <= n; gl++) {//petla po glebokosciach
		cout << "Test dla glebokosci " << gl << "... ";
		Gracz* gracze[2] = { nullptr, nullptr };
		gracze[0] = new PC("Test1", "biale",   roz * roz / 2 - 2, gl);
		gracze[1] = new PC("Test2", "czerwone", roz * roz / 2 - 2, gl);
		gra(gracze, 0);//wyswietlaj=0 czyli gra w tle bez wypisywania planszy
		delete gracze[0];
		delete gracze[1];
		cout << "gotowe." << endl<<endl<<endl;
	}

	cout << endl << "Testy zakonczone. Otworz plik pomiary_czasu.csv w Excelu." << endl;
}

int main() {
	log("Rozpoczecie programu", "przebieg-programu");
	info();

	log("Wypisanie info", "przebieg-programu");
	int n=0;

	Gracz* gracze[2] = { nullptr,nullptr };

	while (n != 3) {
		while (true) {//sprawdzenie poprawnosci i pobranie danych - tryb gry
			cout << endl << endl
				<< "Co wybierasz, gra we 2 osoby (1), gra z komputerem (2), testy wydajnosci (4) czy koniec (3)?: ";
			if (!(cin >> n) || n < 1 || n > 4) {
				cout << "Podano nieprawidlowa opcje! Wpisz 1, 2, 3 lub 4.\n";
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				continue;
			}
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			break;
		}
		if (n == 3) {//koniec gry
			delete gracze[0];
			delete gracze[1];
			return 0;
		}

		if (n == 4) {//testy wydajnosci
			int glebokosc_testu;
			while(true){//sprawdzenie poprawnosci i pobranie danych - glebokosc
				cout << "Podaj glebokosc przeszukiwania drzewa minimax (liczba): ";
				if (!(cin >> glebokosc_testu) || glebokosc_testu < 1) {
					cout << "Podano nieprawidlowa opcje! Wpisz liczbe wieksza od 0.\n";
					cin.clear();
					cin.ignore(numeric_limits<streamsize>::max(), '\n');
					continue;
				}
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				break;
			}
			przeprowadz_testy(glebokosc_testu);
			continue;
		}

		//przed stworzeniem nowych graczy usuniecie starych obiektow
		delete gracze[0];
		delete gracze[1];
		gracze[0] = nullptr;
		gracze[1] = nullptr;

	log("Wybrano tryb gry nr " + to_string(n), "przebieg-programu");
		rozpocznij_gre(n, gracze);//pobranie danych i stworzenie graczy

		srand((unsigned int)time(NULL));
		cout << "Witamy w grze:" << endl;
		string wynik = gra(gracze);//rozpoczecie gry
		cout<<"Rozgrywka dala " << wynik<<endl;

		log("Rozgrywka dala "+wynik, "przebieg-programu");
		cout << endl;

		while (true) {//sprawdzenie poprawnosci i pobranie danych - nowagra/koniecgry
			cout << endl << endl;
			cout << "Jezeli chcesz zagrac jeszcze raz napisz \"1\", jezeli nie daj \"2\": ";
			if (!(cin >> n) || n < 1 || n > 2) {
				cout << "Podano nieprawidlowa opcje! Wpisz 1 lub 2.\n";
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				continue;
			}
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			break;
		}
		if (n == 2)break;//koniec programu
		log("Gra od nowa", "przebieg-programu");
	}

	delete gracze[0];
	delete gracze[1];

	log("Dealokacja zaaokowanej pamieci", "przebieg-programu");
	log("Koniec programu", "przebieg-programu");
	return 0;
}

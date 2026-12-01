#define _CRT_SECURE_NO_WARNINGS
#include "zapis_do_pliku.h"
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <string>
using namespace std;

void log(const string& komunikat, const string& nick) {//funkcja od zapisywania logow z gry
    // Keep user-entered names inside a local, portable filename.
    string safeNick;
    for (unsigned char c : nick) {
        if (safeNick.size() == 64) break;
        const bool safe = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
            (c >= '0' && c <= '9') || c == '-' || c == '_';
        safeNick += safe ? static_cast<char>(c) : '_';
    }
    string nazpliku = "log-" + safeNick + ".txt";

    time_t teraz = time(NULL);
    struct tm* czas = localtime(&teraz);

    FILE* PLIK = fopen(nazpliku.c_str(), "a");
    if (PLIK == NULL) {
        printf("Nie udalo sie otworzyc pliku \"%s\"\n", nazpliku.c_str());
        exit(1);
    }

    fprintf(
        PLIK,
        "%04d.%02d.%02d %02d:%02d:%02d   %s\n",
        czas->tm_year + 1900,
        czas->tm_mon + 1,
        czas->tm_mday,
        czas->tm_hour,
        czas->tm_min,
        czas->tm_sec,
        komunikat.c_str()
    );

    fclose(PLIK);
}

void inicjuj_pomiary() {//tworzy plik CSV od nowa z naglowkiem (nadpisuje poprzednie dane)
    FILE* plik = fopen("pomiary_czasu.csv", "w");
    if (plik != NULL) {
        fprintf(plik, "Glebokosc;Zajete_pola;Czas_ms\n");
        fclose(plik);
    }
}

void zapisz_pomiary(int glebokosc, int zajete_pola, double czas_ms) {//dopisuje wiersz danych do CSV
    FILE* plik = fopen("pomiary_czasu.csv", "a");
    if (plik == NULL) return;
    fprintf(plik, "%d;%d;%.0f\n", glebokosc, zajete_pola, czas_ms);
    fclose(plik);
}

#pragma once
#include <cstdio>
#include "plansza.h"
const int MAX = 50;


/*Klasa Gra - odpowiada za wyswietlanie przebiegu calej gry,
  sprawdzenie poprawnosci danych wprowadzanych przez uzytkownika
  oraz zapisywanie informacji o grze w pliku "gra.txt".
  Sklada sie z:
  - pola typu Plansza
  - tablicy char, ktora przechowuje nick podany przez uzytkownika
  - x oraz y, ktore sa odpowiednio indeksem wiersza i indeksem kolumny pola w tablicy

  - metody wypisujacej cala gre na konsoli: gra()
  - metody sprawdzajacej poprawnosc wprowadzonych danych przy podaniu wiersza: pobierz_wiersz()
  - metody sprawdzajacej poprawnosc wprowadzonych danych przy podaniu kolumny: pobierz_kolumna
  - metdoy sprawdzajacej poprawnosc wprowadzonych danych przy podaniu nicku: pobierz_nick(char *nick)*/
 

class Gra : public Plansza {
protected:
	Plansza plansza;
	char nick[MAX];
	int x, y;
public:
	Gra();
	void gra();
	int pobierz_kolumna();
	int pobierz_wiersz();
	void pobierz_nick(char* nick);
};
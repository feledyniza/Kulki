#pragma once
#include "kulki.h"
const int N = 9;

/*Klasa Plansza - odpowiada za wszystkie zmiany w polozeniu kulek na planszy
podczas gry. Sklada sie z:
- dwuwymiarowej tablicy 9x9 obiektow typu Kulka
- konstruktora domyslnego ktory uzupelnia wszystkie pola planszy na wartosci NULL

- metody wypisujacej plansze: wypisz_plansze()
- metody zwracajacej pole z tablicy: get_pole(int x, int y)
- metody ustawiajacej pole w tablicy: set_pole (int x, int y, Kulka *kulka)
- metody sprawdzajacej czy jest mozliwe przesuniecie punktu (x,y) do docelowego punktu (cel_x, cel_y): czy_ruch(int x, int y, int cel_x, int cel_y)
- pomocniczej metody uzywanej w czy_ruch, ktora sprawdza czy mozna przesunac kulke na podane pole: czy_przesuniecie(int x, int y)
- metody zbijajacej 5 lub wiecej kulek ustawionych w pionie, w poziomie albo na skos, jezeli jest to mozliwe.
  Jesli 5 lub wiecej kulek zostanie zbitych to metoda zwraca ilosc zbitych kulek: zbicie()
- metody losujacej wolne pole, w ktorym mozna umiescic nowa kulke: uzupelnij_tab(Kulka *kulka)
- metody sprawdzajacej czy zapelniono cala plansze: czy_koniec()*/


class Plansza {
private:
	Kulka* tab[N][N];
public:
	Plansza();
	void wypisz_plansze();
	Kulka* get_pole(int x, int y) { return tab[x][y]; }
	void set_pole(int x, int y, Kulka* kulka) { tab[x][y] = kulka; }
	bool czy_ruch(int x, int y, int cel_x, int cel_y);
	bool czy_przesuniecie(int x, int y);
	int zbicie(int x, int y, Kulka* kulka);
	void uzupelnij_tab(Kulka* nowa_kulka);
	bool czy_koniec();
};
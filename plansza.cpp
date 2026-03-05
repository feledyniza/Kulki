#include "plansza.h"
#include <windows.h>
#include <iostream>
#include <cstdlib>
#include <ctime>
#pragma execution_character_set("utf-8")
using namespace std;

Plansza::Plansza() {
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			tab[i][j] = NULL;
		}
	}
};

bool Plansza::czy_ruch(int x, int y, int cel_x, int cel_y) {
	if (czy_przesuniecie(cel_x, cel_y) == false) return false;
	bool zmiana = true, odwiedzone[N][N] = { false };
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			odwiedzone[i][j] = false;
		}
	}
	odwiedzone[x][y] = true;
	while (zmiana == true) {
		if (odwiedzone[cel_x][cel_y] == true) return true;
		zmiana = false;
		for (int i = 0; i < N; i++) {
			for (int j = 0; j < N; j++) {
				if (odwiedzone[i][j] == true) {
					//gora
					if (i > 0 && odwiedzone[i - 1][j] == false && (czy_przesuniecie(i - 1, j) == true)) {
						odwiedzone[i - 1][j] = true;
						zmiana = true;
					}
					//dol
					if (i < N - 1 && odwiedzone[i + 1][j] == false && (czy_przesuniecie(i + 1, j) == true)) {
						odwiedzone[i + 1][j] = true;
						zmiana = true;
					}
					//prawo
					if (j < N - 1 && odwiedzone[i][j + 1] == false && (czy_przesuniecie(i, j + 1) == true)) {
						odwiedzone[i][j + 1] = true;
						zmiana = true;
					}
					//lewo
					if (j > 0 && odwiedzone[i][j - 1] == false && (czy_przesuniecie(i, j - 1) == true)) {
						odwiedzone[i][j - 1] = true;
						zmiana = true;
					}
				}
			}
		}
	}
	return false;
}

bool Plansza::czy_przesuniecie(int x, int y) {
	if (get_pole(x, y) == NULL && x < N && y < N && x >= 0 && y >= 0) return true;
	return false;
}

int Plansza::zbicie(int x, int y, Kulka* kulka) {
	int k_x[4] = { 1,0,1,-1 }, k_y[4] = { 0,1,1,1 }, ile_pkt = 0, ind_x = 0, ind_y = 0;
	Kolor kolor = kulka->get_kolor();
	for (int i = 0; i < 4; i++) {
		int start_x = x, start_y = y;
		ile_pkt = 1;
		ind_x = x + k_x[i]; ind_y = y + k_y[i];
		// w kierunku 
		while (ind_x >= 0 && ind_x < N && ind_y >= 0 && ind_y < N) {
			Kulka* k = get_pole(ind_x, ind_y);
			if (k == NULL || k->get_kolor() != kolor) break;
			ind_x += k_x[i]; ind_y += k_y[i];
			ile_pkt++;
		}
		// w przeciwnym kierunku
		ind_x = x - k_x[i]; ind_y = y - k_y[i];
		while (ind_x >= 0 && ind_x < N && ind_y >= 0 && ind_y < N) {
			Kulka* k = get_pole(ind_x, ind_y);
			if (k == NULL || k->get_kolor() != kolor) break;
			start_x = ind_x; start_y = ind_y;
			ind_x -= k_x[i]; ind_y -= k_y[i];
			ile_pkt++;
		}
		if (ile_pkt >= 5) {
			ind_x = start_x; ind_y = start_y;
			for (int j = 0; j < ile_pkt; j++) {
				delete tab[ind_x][ind_y];
				tab[ind_x][ind_y] = NULL;
				ind_x += k_x[i]; ind_y += k_y[i];
			}
			return ile_pkt;
		}
	}
	return 0;
}


void Plansza::wypisz_plansze() {
	printf("\n\n   ");
	for (int i = 0; i < N; i++) {
		printf("%d ", i + 1);
	}
	printf("\n   ");
	for (int i = 0; i < N; i++) {
		printf("__");
	}
	printf("\n");
	for (int i = 0; i < N; i++) {
		printf("%c |", 'A' + i);
		for (int j = 0; j < N; j++) {
			Kulka* pokaz = get_pole(i, j);
			if (pokaz == NULL) {
				printf(" ");
			}
			else {
				pokaz->rysuj_kulke();
			}
			printf(" ");
		}
		printf("\n");
	}
	printf("\n\n");
}


void Plansza::uzupelnij_tab(Kulka* nowa_kulka) {
	int ind_x = 0, ind_y = 0;
	ind_x = rand() % 9; ind_y = rand() % 9;
	while (tab[ind_x][ind_y] != NULL) {
		ind_x = rand() % 9; ind_y = rand() % 9;
	}
	set_pole(ind_x, ind_y, nowa_kulka);
}

bool Plansza::czy_koniec() {
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			if (tab[i][j] == NULL) return false;
		}
	}
	return true;
}
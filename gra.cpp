#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include "gra.h"
#include <cstdio>
#include <iostream>
#include <ctime>
#include <cstdlib>

Gra::Gra() : nick("brak"), x(0), y(0) {};

void Gra::pobierz_nick(char* nick) {
	int i = 0;
	for (i = 0; i < MAX; i++) {
		scanf_s("%c", &nick[i], 1);
		if (nick[i] == '\n') break;
	}
	nick[i] = '\0';
}


int Gra::pobierz_kolumna() {
	int liczba = 0;
	while (scanf_s("%d", &liczba) != 1 || (liczba < 0 || liczba >= N + 1) || getchar() != '\n') {
		printf("Bledne dane.\nPopraw: ");
		while (getchar() != '\n')
			;
	}
	return liczba;
}

int Gra::pobierz_wiersz() {
	int liczba = 0;
	char znak = ' ';
	while (scanf_s(" %c", &znak, 1) != 1 || (znak != 'A' && znak != 'B' && znak != 'C' && znak != 'D' && znak != 'E' && znak != 'F' && znak != 'G' && znak != 'H' && znak != 'I')) {
		printf("Bledne dane.\nPopraw: ");
		while (getchar() != '\n')
			;
	}
	liczba = znak - 'A';
	return liczba;
}



void Gra::gra() {
	char wybor = 'N';
	Kulka* tab_k[3] = { 0 };
	int x2 = 0, y2 = 0, punkty = 0, zbite_kulki = 0, i = 1, ile_kulek = 0;
	FILE* plik = NULL;
	plik = fopen("gra.txt", "a");
	if (plik == NULL) {
		printf("Blad otwarcia pliku.\n");
		exit(1);
	}
	fprintf(plik, "\n\nRozpoczeto gre.\n");
	printf("Podaj swoj nick: ");
	pobierz_nick(nick);
	fprintf(plik, "Nick gracza: %s\n", nick);
	for (int i = 0; i < 3; i++) {
		tab_k[i] = tab_k[i]->losuj_kulke();
		plansza.uzupelnij_tab(tab_k[i]);
		ile_kulek++;
	}
	plansza.wypisz_plansze();
	while (plansza.czy_koniec() != true) {
		printf("\n\n%d. RUNDA\nNa planszy pojawia sie kulki: ", i);
		for (int i = 0; i < 3; i++) {
			tab_k[i] = tab_k[i]->losuj_kulke();
			tab_k[i]->rysuj_kulke(); printf(" ");
		}
		printf("\nPodaj znak wiersza od A do I: ");
		x = pobierz_wiersz();
		printf("Podaj numer kolumny od 1 do 9: ");
		y = pobierz_kolumna();
		y--;
		Kulka* do_przesuniecia = plansza.get_pole(x, y);
		if (do_przesuniecia == NULL) {
			printf("\nW tym polu nie ma kulki. Wybierz jeszcze raz: ");
			continue;
		}
		printf("\nPodaj znak wiersza od A do I, do ktrego chcesz przesunac kulke: ");
		x2 = pobierz_wiersz();
		printf("Podaj numer wiersz od 1 do 9, do ktorego chcesz przesunac kulke: ");
		y2 = pobierz_kolumna();
		y2--;
		if (plansza.czy_przesuniecie(x2, y2) != true) {
			printf("W tym polu jest juz kulka. Wybierz jeszcze raz: ");
			continue;
		}
		if (plansza.czy_ruch(x, y, x2, y2) == true) {
			plansza.set_pole(x, y, NULL);
			plansza.set_pole(x2, y2, do_przesuniecia);
			zbite_kulki = plansza.zbicie(x2, y2, do_przesuniecia);
			if (zbite_kulki >= 5) {
				punkty += zbite_kulki;
				printf("\nZbito %d kulek.\n", zbite_kulki);
				ile_kulek -= zbite_kulki;
				fprintf(plik, "\nW %d. rundzie gracz %s zdobyl %d punktow.\n", i, nick, zbite_kulki);
			}
			else {
				if ((81 - ile_kulek) == 0) break;
				if (ile_kulek > 78) {
					plansza.uzupelnij_tab(tab_k[i]);
					ile_kulek++;
					if ((81 - ile_kulek) == 0) break;
				}
				else {
					for (int i = 0; i < 3; i++) {
						plansza.uzupelnij_tab(tab_k[i]);
						ile_kulek++;
					}
					zbite_kulki = plansza.zbicie(x2, y2, do_przesuniecia);
					if (zbite_kulki >= 5) {
						punkty += zbite_kulki;
						printf("\nZbito %d kulek\n", zbite_kulki);
						ile_kulek -= zbite_kulki;
					}
					fprintf(plik, "\nW %d. rundzie gracz %s zdobyl %d punktow.\n", i, nick, zbite_kulki);
				}
			}
			plansza.wypisz_plansze();
			printf("Punkty: %d\n", punkty);
		}
		else {
			printf("Zly ruch. Sprobuj jeszcze raz.\n");
			continue;
		}
		if (plansza.czy_koniec() == true) break;
		printf("\nCzy chcesz zakonczyc gre?\nT - Tak\nN - Nie\n");
		while (scanf_s(" %c", &wybor, 1) != 1 || (wybor != 'T' && wybor != 'N')) {
			printf("\nNie ma takiego wyboru.\nWybierz jeszcze raz: ");
			while (getchar() != '\n')
				;
		}
		wybor = (wybor == 'T') ? 'T' : 'N';
		if (wybor == 'T') {
			fprintf(plik, "Uzytkownik %s zakonczyl gre.\n Ilosc uzyskanych punktow: %d\n\nZakonczono gre.\n", nick, punkty);
			fclose(plik);
			break;
			return;
		}
		i++;
	}
	if (wybor == 'T') {
		printf("\nUzytkownik %s zakonczyl gre.\n", nick);
	}
	else {
		printf("\n\nCala plansza jest juz zapelniona.\n");
	}
	printf("\nIlosc zdobytych punktow w calej grze: %d\nZakonczono gre.\n\n", punkty);
	fprintf(plik, "Rozegrano %d rund.\nIlosc zdobytych punktow: %d\nZakonczono gre.\n\n", i, punkty);
	fclose(plik);
}

int main() {
	srand((unsigned)time(NULL));
	SetConsoleOutputCP(CP_UTF8);
	Gra rozgrywka;
	rozgrywka.gra();
}

#include "kulki.h"
#include <iostream>
#include <windows.h>
#include <cstdlib>
#include <ctime>
#pragma execution_character_set("utf-8")
using namespace std;

Kulka ::~Kulka() {};
Kulka::Kulka(Kolor k) : kolor(k) {};


Kulka* Kulka::losuj_kulke() {
	Kolor wybor = (Kolor)(rand() % 6);
	Kulka* nowa = NULL;
	switch (wybor) {
	case Czerwona: {
		nowa = new KulkaCzerwona();
		break;
	}
	case Zielona: {
		nowa = new KulkaZielona();
		break;
	}
	case Zolta: {
		nowa = new KulkaZolta();
		break;
	}
	case Niebieska: {
		nowa = new KulkaNiebieska();
		break;
	}
	case Biala: {
		nowa = new KulkaBiala();
		break;
	}
	case Szara: {
		nowa = new KulkaSzara();
		break;
	}
	}
	return nowa;
}

void KulkaCzerwona::rysuj_kulke() {
	cout << "\033[31m●\033[0m";
}

void KulkaZielona::rysuj_kulke() {
	cout << "\033[32m●\033[0m";
}

void KulkaNiebieska::rysuj_kulke() {
	cout << "\033[34m●\033[0m";
}

void KulkaZolta::rysuj_kulke() {
	cout << "\033[33m●\033[0m";
}

void KulkaBiala::rysuj_kulke() {
	cout << "\033[37m●\033[0m";
}

void KulkaSzara::rysuj_kulke() {
	cout << "\033[90m●\033[0m";
}
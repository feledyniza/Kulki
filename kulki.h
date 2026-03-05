#pragma once

enum Kolor {Zielona, Czerwona, Niebieska, Zolta,Biala,Szara};

/*Klasa Kulka - klasa bazowa reprezentujaca kulke na planszy.
  Sklada sie z:
  - pola kolor
  - konstruktora z argumentem okreslajacy kolor kulki
  - destruktora
  
  - metody losujacej kulke losowym kolorze: losuj_kulke()
  - metody zwracajacej kolor kulki: get_kolor()
  - wirtualnej metody do rysowania kulki w roznych kolorach: rysuj_kulke*/

class Kulka {
protected:
	Kolor kolor;
public:
	virtual void rysuj_kulke() =0;
	Kulka *losuj_kulke() ;
	Kolor get_kolor() { return kolor; };
	Kulka(Kolor k);
	virtual ~Kulka();
};

/*Klasy pochodne dziedziczace po klasie Kulka - reprezentuja kulki
  w roznych kolorach: zielonym, czerwonym, niebieskim, zoltym, bialym
  i szarym. Kazda z nich ma:
  - konstruktor domyslny ustawiajacy kolor kulki

  - metode rysujaca kulke w odpowiednim kolorze*/

class KulkaZielona : public Kulka {
public: 
	KulkaZielona() : Kulka(Zielona) {};
	void rysuj_kulke();
};

class KulkaCzerwona : public Kulka {
public:
	KulkaCzerwona() : Kulka(Czerwona) {};
	void rysuj_kulke();
};

class KulkaNiebieska : public Kulka {
public:
	KulkaNiebieska() : Kulka(Niebieska) {};
	void rysuj_kulke();
};

class KulkaZolta : public Kulka {
public:
	KulkaZolta() : Kulka(Zolta) {};
	void rysuj_kulke();
};

class KulkaBiala : public Kulka {
public:
	KulkaBiala() : Kulka(Biala) {};
	void rysuj_kulke();
};

class KulkaSzara : public Kulka {
public:
	KulkaSzara() : Kulka(Szara) {};
	void rysuj_kulke();
};
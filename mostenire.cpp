#include<iostream>
#include<string>

using namespace std;

class ExceptieSalariu : public exception {
public:
	ExceptieSalariu(const char* mesaj) : exception(mesaj) {}
};

class Angajat {
protected:
	const int marca;
	string nume;
	float salariuBaza;
public:
	static const float SALARIU_MINIM;
	Angajat() :marca(0), nume("Popescu Ion"), salariuBaza(4000) {
	}

	Angajat(int marcaA, string numeA, float salariuA) :marca(marcaA), nume(numeA), salariuBaza(salariuA) {
		if (salariuBaza < SALARIU_MINIM) {
			throw ExceptieSalariu("Salariu prea mic!");
		}
	}

	virtual void afisare() {
		cout << endl << "Marca: " << this->marca;
		cout << endl << "Nume: " << this->nume;
		cout << endl << "Salariu baza: " << this->salariuBaza;
	}

	~Angajat() {
	}

	virtual float getProcentBonus() = 0;
};

const float Angajat::SALARIU_MINIM = 2500;

class AngajatBonusat : public Angajat {
private:
	float procentBonus;
public:
	AngajatBonusat() :Angajat() {
		this->procentBonus = 0;
	}

	AngajatBonusat(int marcaA, string numeA, float salariuA, float procentBonusA)
		:Angajat(marcaA, numeA, salariuA) {
		this->procentBonus = procentBonusA;
	}

	void afisare() {
		this->Angajat::afisare();
		cout << endl << "Procent bonus: " << this->procentBonus;
	}

	float getProcentBonus() {
		return this->procentBonus;
	}

};

class CalculTaxe {
public:
	virtual int calculCas(int salariu, int procent) = 0;
	virtual int calculImpozit(int salariu, int procent) = 0;
};

class DepartamentFinanciar : public CalculTaxe {
public:
	DepartamentFinanciar() {}

	int calculCas(int salariu, int procent) {
		return salariu * procent / 100;
	}

	int calculImpozit(int salariu, int procent) {
		return salariu - (salariu * procent / 100);
	}
};

void main() {
	

	Angajat* vectorAngajati[3];

	vectorAngajati[0] = new AngajatBonusat(1, "Ana", 4500, 10);
	vectorAngajati[1] = new AngajatBonusat(2, "Mihai", 5000, 15);
	vectorAngajati[2] = new AngajatBonusat(3, "Elena", 6000, 20);

	for (int i = 0; i < 3; i++) {
		vectorAngajati[i]->afisare();
		delete vectorAngajati[i];
	}

	Angajat* pAngajat = new AngajatBonusat();
	pAngajat->afisare();
	delete pAngajat;

	CalculTaxe* calcul = new DepartamentFinanciar();
	cout << endl << "CAS: " << calcul->calculCas(5000, 25);

	delete calcul;
}

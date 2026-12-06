#include <iostream>
#include <string>
#include <exception>

using namespace std;

class ExceptiePret : public exception {
public:
	ExceptiePret(const char* mesaj) : exception(mesaj) {}
};

class Produs {
protected:
	const int codProdus;
	string denumire;
	float pretBaza;
public:
	static const float PRET_MINIM;

	Produs() : codProdus(0), denumire("Laptop Standard"), pretBaza(2500) {}

	Produs(int codP, string denumireP, float pretP)
		: codProdus(codP), denumire(denumireP), pretBaza(pretP) {
		if (pretBaza < PRET_MINIM) {
			throw ExceptiePret("Pretul de baza este prea mic!");
		}
	}

	virtual void afisare() {
		cout << endl << "Cod produs: " << this->codProdus;
		cout << endl << "Denumire: " << this->denumire;
		cout << endl << "Pret baza: " << this->pretBaza;
	}

	virtual ~Produs() {}

	virtual float getProcentReducere() = 0;
};

const float Produs::PRET_MINIM = 100;

class ProdusRedus : public Produs {
private:
	float procentReducere;
public:
	ProdusRedus() : Produs() {
		this->procentReducere = 0;
	}

	ProdusRedus(int codP, string denumireP, float pretP, float procentReducereP)
		: Produs(codP, denumireP, pretP) {
		this->procentReducere = procentReducereP;
	}

	void afisare() {
		this->Produs::afisare();
		cout << endl << "Procent reducere: " << this->procentReducere;
	}

	float getProcentReducere() {
		return this->procentReducere;
	}
};

class CalculPret {
public:
	virtual int calculDiscount(int pret, int procent) = 0;
	virtual int calculPretFinal(int pret, int procent) = 0;
};

class MagazinOnline : public CalculPret {
public:
	MagazinOnline() {}

	int calculDiscount(int pret, int procent) {
		return pret * procent / 100;
	}

	int calculPretFinal(int pret, int procent) {
		return pret - (pret * procent / 100);
	}
};

int main() {
	Produs* vectorProduse[3];

	vectorProduse[0] = new ProdusRedus(101, "Tastatura", 300, 10);
	vectorProduse[1] = new ProdusRedus(102, "Monitor", 1200, 15);
	vectorProduse[2] = new ProdusRedus(103, "Telefon", 3500, 20);

	for (int i = 0; i < 3; i++) {
		vectorProduse[i]->afisare();
		delete vectorProduse[i];
	}

	Produs* pProdus = new ProdusRedus();
	pProdus->afisare();
	delete pProdus;

	CalculPret* calcul = new MagazinOnline();
	cout << endl << "Discount: " << calcul->calculDiscount(1200, 15);
	cout << endl << "Pret final: " << calcul->calculPretFinal(1200, 15);

	delete calcul;
	return 0;
}

#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>

using namespace std;

class Calatorie {
private:
	float pret = 0;

public:
	Calatorie() {}

	Calatorie(float pret) {
		this->pret = pret;
	}

	float getPret() {
		return this->pret;
	}
};

class Vacanta {
private:
	// Relație 1:1
	Calatorie calatorie;
	string destinatie;

public:
	
	Vacanta(string dest, float pret) {
		this->destinatie = dest;
		this->calatorie = Calatorie(pret);
	}

	string getDestinatie() {
		return this->destinatie;
	}

	Calatorie getCalatorie() {
		return this->calatorie;
	}

	Vacanta(const Vacanta& v) {
		this->destinatie = v.destinatie;
		this->calatorie = v.calatorie;
	}
};

int main() {
	Vacanta v1("Budapesta", 500);
	cout << endl << "Pretul primei calatorii din "
		<< v1.getDestinatie() << " este de "
		<< v1.getCalatorie().getPret() << " euro.";

	Vacanta v2 = v1;

	cout << endl << "Pretul pentru a doua calatorie din "
		<< v2.getDestinatie() << " este de "
		<< v2.getCalatorie().getPret() << " euro.";

	Vacanta v3("Roma", 860);
	cout << endl << "Pretul pentru  a treia calatorie in "
		<< v3.getDestinatie() << " este de "
		<< v3.getCalatorie().getPret() << " euro.";

	return 0;
}

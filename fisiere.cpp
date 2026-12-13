#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <fstream>
using namespace std;

class Tren {
private:

	string ruta = "Necunoscuta";
	char* codTren = nullptr;
	int nrVagoane = 0;
	bool rapid = true;

public:


	Tren() {

	}

	Tren(string ruta, const char* codTren, int nrVagoane, bool rapid) {
		this->ruta = ruta;
		this->nrVagoane = nrVagoane;
		this->rapid = rapid;

		this->codTren = new char[strlen(codTren) + 1];
		strcpy_s(this->codTren, strlen(codTren) + 1, codTren);
	}

	~Tren() {
		if (this->codTren != nullptr) {
			delete[] this->codTren;
		}
	}

	Tren(const Tren& c) {
		this->ruta = c.ruta;
		this->nrVagoane = c.nrVagoane;
		this->rapid = c.rapid;

		if (c.codTren != nullptr) {

			this->codTren = new char[strlen(c.codTren) + 1];
			memcpy(this->codTren, c.codTren, strlen(c.codTren) + 1);
		}
		else {
			this->codTren = nullptr;
		}
	}

	friend void operator<<(ostream& out, Tren t) {
		out << endl << "Ruta: " << t.ruta;
		out << endl << "Nr vagoane: " << t.nrVagoane;
		out << endl << (t.rapid ? "Este rapid" : "Nu este rapid");
		if (t.codTren != nullptr) {
			out << endl << "Codul trenului este :" << string(t.codTren);
		}
		else {
			out << endl << "Cod tren default";
		}
	}


	friend void operator>>(istream& in, Tren& t);



	friend void operator<<(fstream& outFile, Tren t) {
	
		outFile << t.ruta << endl;
		outFile << t.nrVagoane << endl;
		outFile << t.rapid << endl;
		outFile << t.codTren << endl;

	}


	friend void operator>>(ifstream& inFile, Tren& t) {
		inFile >> t.ruta;
		inFile >> t.nrVagoane;
		inFile >> t.rapid;

		if (t.codTren != nullptr) {
			delete[] t.codTren;
			t.codTren = nullptr;
		}

		char buffer[20];
		inFile >> buffer;

		t.codTren = new char[strlen(buffer) + 1];
		strcpy_s(t.codTren, strlen(buffer) + 1, buffer);

	}


};


void main() {
	Tren regio("Bucuresti_Brasov", "R2027", 6, true);
	cout << regio;

	
	fstream fileStream("Tren.txt", ios::out);
	fileStream << regio;
	
	fileStream.close();

	
	Tren regioCopie;
	cout << regioCopie;
	ifstream inputFileStream("Tren.txt", ios::in);
	
	inputFileStream >> regioCopie;
	inputFileStream.close();

	cout << regioCopie;

}

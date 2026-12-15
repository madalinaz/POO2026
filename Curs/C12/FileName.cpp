#include<iostream>
#include<fstream>
using namespace std;

enum TipAmbalaj {
	CUTIE = 0, HARTIE = 1, GLOB = 2
};

class ExceptieVarsta : public exception {
public:
	string what() {
		return "Varsta invalida";
	}
};

ostream& operator<<(ostream& out, TipAmbalaj ambalaj) {
	if (ambalaj == 0)
		out << "Cutie";
	else if (ambalaj == 1)
		out << "Hartie";
	else if (ambalaj == 2)
		out << "Glob";
	else out << "-";
	return out;
}

class Cadou {
	char denumire[21];
	float pret=0;
	string destinatar ="-";
	TipAmbalaj ambalaj;

public:
	Cadou() {
		strcpy(this->denumire, "-");
	}

	Cadou(const char _denumire[21], float _pret, string _destinatar, TipAmbalaj _ambalaj) {
		strcpy(this->denumire, _denumire);
		if (_pret > 10 && _pret < 1000) {
			this->pret = _pret;
		}
		else {
			this->pret = 10;
		}
		this->destinatar = _destinatar;
		this->ambalaj = _ambalaj;
	}

	void setPret(float _pret) {
		if (_pret < 10) {
			//cout << "Pret prea mic";
			throw exception("Pretul este prea mic");//arunca un obj de tip exception
		}
		if (_pret > 1000) {
			throw exception("Pretul este prea mare");//arunca un obj de tip exception
		}
		this->pret = _pret;
	}

	void setDestinatar(string _destinatar) {
		if (_destinatar.length() == 0) {
			throw - 1;
		}
		this->destinatar = _destinatar;
	}

	void setDestinatar2(string _destinatar) {
		if (_destinatar.length() == 0) {
			throw new exception("lungimea sirului destinatarului nu este conforma");
		}
		this->destinatar = _destinatar;
	}

	friend ostream& operator<<(ostream& out, const Cadou& c) {
		out << "\nDenumire: " << c.denumire;
		out << "\nPret: " << c.pret;
		out << "\nDestinatar: " << c.destinatar;
		out << "\nTip ambalaj: " << c.ambalaj;
		return out;
	}

	friend ofstream& operator<<(ofstream& fOut, const Cadou& c) {
		fOut << c.denumire;
		fOut << endl << c.pret;
		fOut << endl << c.destinatar;
		fOut << endl << c.ambalaj;
		return fOut;
	}

	friend istream& operator>>(ifstream& fIn, Cadou& c) {
		//NU adaugam mesaje de tipul cout<<"ïntroduceti denumirea: " pentru ca folosim fisierul, iar valorile se citesc direct
		fIn >> c.denumire;
		fIn >> c.pret;
		fIn >> c.destinatar;
		int x = 0;
		fIn >> x;
		c.ambalaj = (TipAmbalaj)x;//TO DO de testat ce se intampla daca citim x care NU face parte din codurile din enumeratie
		return fIn;
	}

	void serializare(ofstream& f) {
		//scriere char*
		//1.scriere lg sir
		int lg = strlen(this->denumire)+1;
		f.write((char*)&lg, sizeof(int));
		//2.scriere sir de caractere
		f.write(this->denumire, lg);

		//scriere de float
		f.write((char*) & this->pret, sizeof(float));

		//scriere string
		lg = this->destinatar.length() + 1;
		f.write((char*)&lg, sizeof(int));
		f.write(this->destinatar.data(), lg);

		//to do pe enum
	}

	void deserializare(ofstream& f) {
		//TO DO HOME
	}
};

int main() {
	Cadou c1("stilou", 150, "Gigel", TipAmbalaj::HARTIE);
	cout << c1;
	try {
		c1.setPret(350);
		cout << "\nSecvente de cod dupa apel setPret care poate arunca exceptie";
	}
	catch (exception ex) {
		cout << "\nS-a aruncat exceptie. Mesajul este: ";
		cout << ex.what();
	}
	cout << c1;

	try {
		c1.setPret(7);
		cout << "\nSecvente de cod dupa apel setPret care poate arunca exceptie";
	}
	catch (exception ex) {
		cout << "\nS-a aruncat exceptie. Mesajul este: ";
		cout << ex.what();
	}
	cout << c1;

	try {
		c1.setDestinatar("");
		cout << c1;
	}
	catch (int ex) {
		if (ex == -1)
			cout << "\nS-a aruncat exceptie. Mesajul este: denumirea nu are suficiente caractere";
		else
			cout << "\nS-a aruncat o exceptie dar despre care nu se cunoaste nimic";
	}


	try {
		c1.setDestinatar2("");
		cout << c1;
	}
	catch (exception* ex) {
		cout << "\nS-a aruncat exceptie. Mesajul este: ";
		cout << ex->what();
		delete ex;
	}
	catch (int altTipDeExceptie) {
		cout << "\nS-a aruncat altceva in afara de exception*";
	}
	catch (...) {
		cout << "\nSe apeleaza atunci cand arunca orice alt tip de exceptie care NU a fost tratat";
	}

	cout << "\n\n\n--------------------FISIERE TEXT---------------------\n";
	ofstream fOut("cadouri.txt");
	cout << c1;
	fOut << c1;//se apeleaza ostream << Cadou pentru ca ofstream is a ostream
	fOut.close();

	ifstream fIn("cadouri.txt");
	Cadou c2;
	fIn >> c2;
	cout << c2;
	fIn.close();

	//TO DO IN CONTEXT DE FISIERE TEXT
	//CU ROL DE RAPORTARE
	//sa se implementeze functia care primeste o lista/colectie de cadouri si afiseaza intr-un fisier tip raport cele mai scumpe k cadouri
	//fct care primeste un vector de cadouri si afiseaza cadourile grupate pe destinatari intr-un fisier

	cout << "\n\n\n--------------------FISIERE BINARE---------------------\n"; 
	//scriere in fisier binar ->serializare
	//citirea din fisier binar ->deserializare

	ofstream f("cadouri.bin", ios::binary);
	c1.serializare(f);
	f.close();
	//recomandare: citirea sa se faca intr-un alt obj
	Cadou c3;
	c3.deserializare(f);
	cout << c3;

	return 0;
}
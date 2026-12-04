#include<iostream>
using namespace std;

class Produs {
	int id=0;
	string denumire="-";
	int stoc=0;

public:
	Produs() {

	}

	Produs(int _id, string _denumire, int _stoc) {
		this->id = _id;
		this->denumire = _denumire;
		this->stoc = _stoc;
	}

	friend ostream& operator<<(ostream& out, const Produs& p) {
		out << "\nId: " << p.id << ", denumire: " << p.denumire << ", stoc: " << p.stoc;
		return out;
	}

	friend class Magazin;

	char operator[](int _index) {
		//validari pe index
		return this->denumire[_index];
	}

	friend istream& operator>>(istream& in, Produs& p) {
		cout << "\nIntroduceti id: ";
		in >> p.id;
		cout << "\nIntroduceti denumire: ";
		in >> p.denumire;
		cout << "Introduceti stoc: ";
		in >> p.stoc;
		return in;
	}
};

class CadouCraciun {
	Produs p;
	//string culoareAmbalaj;
	//int grosimeFunda;
	string mesajFelicitare;

public:
	CadouCraciun(Produs _p, string _mesajFelicitare) {
		this->p = _p;
		this->mesajFelicitare = _mesajFelicitare;
	}

	friend ostream& operator<<(ostream& out, const CadouCraciun& c) {
		out << "\nCadoul: ";
		out << c.p;//c.p ->Produs
		out << "\nMesaj felicitare: " << c.mesajFelicitare;
		return out;
	}

};

//lista de obiecte
class Magazin1 {
	string denumireMagazin;
	Produs listaProduse[100];
	int nrProduse;
};

class Magazin11 {
	string denumireMagazin;
	Produs* produs;
};



class Magazin3 {
	string denumireMagazin;
	Produs* listaProduse[100];
	int nrProduse;
};

class Magazin4 {
	string denumireMagazin;
	Produs** listaProduse;
	int nrProduse;
};

class Magazin {
	string denumireMagazin="-";
	Produs* listaProduse=nullptr;
	int nrProduse=0;

public:
	Magazin(string _denumireMagazin) {
		this->denumireMagazin = _denumireMagazin;
	}

	Magazin& operator+=(Produs p) {
		Produs* copie = new Produs[this->nrProduse + 1];
		for (int i = 0; i < this->nrProduse; i++)
			copie[i] = this->listaProduse[i];
		copie[this->nrProduse] = p;
		delete[] this->listaProduse;
		this->listaProduse = copie;
		this->nrProduse++;
		return *this;
	}

	operator int() {
		int stocTotal = 0;
		for (int i = 0; i < this->nrProduse; i++) {
			stocTotal += this->listaProduse[i].stoc;
		}
		return stocTotal;
	}

	friend ostream& operator<<(ostream& out, const Magazin& m) {
		out << "\nDenumire magazin: " << m.denumireMagazin;
		out << "\nNr produse: " << m.nrProduse;
		out << "\nLista produse: ";
		for (int i = 0; i < m.nrProduse; i++) {
			out << m.listaProduse[i];
		}
		return out;
	}

	~Magazin() {
		delete[] this->listaProduse;
		this->listaProduse = nullptr;
	}

	Produs operator[](int _index) {
		//validare pe index
		return this->listaProduse[_index];
	}

	bool operator()(int _id) {
		for (int i = 0; i < this->nrProduse; i++) {
			if (this->listaProduse[i].id == _id)
				return true;
		}
		return false;
	}

	friend istream& operator>>(istream& in, Magazin& m) {
		//!!!!Magazin are alocare dinamica
		delete[] m.listaProduse;
		m.listaProduse = nullptr;

		cout << "\nIntroduceti denumire magazin: ";
		in >> m.denumireMagazin;
		cout << "Introduceti nr produse: ";
		/*int x;
		in >> x;
		for (int i = 0; i < x; i++) {
			cout << "Introduceti produs: ";
			Produs p;
			in >> p;
			m += p;
		}*/

		in >> m.nrProduse;
		m.listaProduse = new Produs[m.nrProduse];
		for (int i = 0; i < m.nrProduse; i++)
			in >> m.listaProduse[i];
		return in;
	}
};

int main() {
	Produs p1(12, "stilou1", 100);
	Produs p2(13, "stilou2", 140);
	Produs p3(14, "stilou3", 180);
	Produs p4(15, "stilou4", 200);

	//compunere/agregare/ has a
	//Magazin has a Produs
	//shallow copy/deep copy
	CadouCraciun cc(p1, "mesaj La multi ani!");
	cout << cc;

	cout << "\n----------Magazin----------";
	Magazin m("Butic ASE");
	cout << m;
	m += p1;
	m += p2;
	cout << m;

	int stocTotal = (int)m;
	cout << "\nStoc total: " << stocTotal;

	char caracter = m[0][1];
	cout << "\nAcel caracter: " << caracter;

	//op functie
	bool gasit = m(12);
	cout << "\nS-a gasit 12???? " << gasit;
	cin >> m;
	cout << m;
	return 0;
}
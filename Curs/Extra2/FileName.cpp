#include <iostream>
using namespace std;

class Produs {

	const int ID;
	string denumire = "-";
	int stoc = 0;
	float pret = 0.0f;
	int vanzari[30];
	int nrZile = 0;
	static const int dimMAX = 30;

public:

	Produs(int _ID, string _denumire, int _stoc, float _pret, int _vanzari[], int _nrZile) :ID(_ID) {
		this->denumire = _denumire;
		this->stoc = _stoc;
		this->pret = _pret;
		this->nrZile = _nrZile;
		for (int i = 0; i < this->nrZile; i++) {
			this->vanzari[i] = _vanzari[i];
		}
	}

	Produs(int _ID, string _denumire) :ID(_ID) {
		this->denumire = _denumire;
	}

	Produs& operator+=(int x) {
		if (x >= this->stoc) {
			return *this;
		}

		if (this->nrZile == Produs::dimMAX) {
			return *this;
		}

		this->nrZile++;
		this->vanzari[this->nrZile - 1] = x;
		this->stoc -= x;

		return *this;
	}

	explicit operator float() {
		return this->pret;
	}

	Produs& operator=(const Produs& p) {
		if (this != &p) {
			this->denumire = p.denumire;
			this->stoc = p.stoc;
			this->pret = p.pret;
			this->nrZile = p.nrZile;
			for (int i = 0; i < this->nrZile; i++) {
				this->vanzari[i] = p.vanzari[i];
			}
		}
		return *this;
	}

	//friend Produs operator+(int x,const Produs& p) {
	//	Produs rez = p;
	//	rez.stoc += x;
	//	return rez;
	//}

	friend Produs operator+ (int x, Produs p) {
		p.stoc += x;
		return p;
	}

	friend ostream& operator<< (ostream& out, const Produs& p) {
		out << "\nDenumire produs: " << p.denumire;
		out << "\nStoc produs: " << p.stoc;
		out << "\nPret produs: " << p.pret;
		out << "\nNr Zile: " << p.nrZile;
		out << "\nVanzari: ";
		for (int i = 0; i < p.nrZile; i++) {
			out << p.vanzari[i] << " ";
		}
		out << endl;
		return out;
	}

};

static const int dimMax;

int main() {

	int v[] = { 5, 3, 8 };
	Produs p1(12, "Pix", 100, 2.5, v, 3);
	Produs p2(13, "Caiet"); //produs nou, fara stoc, pret si vanzari inregistrate
	cout << p1 << p2;
	p1 += 7; //se inregistreaza vanzarea zilei urmatoare, in limita stocului disponibil
	cout << p1;
	float valoare = (float)p1; //se va alege o implementare cu sens in contextul clasei Produs
	cout << valoare;
	cout << "---------------------------------";
	cout << p1 << p2;
	p2 = 10 + p1; //p2 preia toate datele lui p1, cu stocul suplimentat cu 10 bucati
	cout << p1 << p2;

	return 0;
}
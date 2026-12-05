#include <iostream>
using namespace std;

class Produs {
	const int id;
	string denumire = "-";
	int stoc = 0;
	float pret = 0.0f;
	int vanzari[30];
	int nrZile = 0;
	static const int dimMax;

public:
	Produs(int _id, string _denumire, int _stoc, float _pret, int _vanzari[], int _nrZile) :id(_id) {
		this->denumire = _denumire;
		this->stoc = _stoc;
		this->pret = _pret;
		this->nrZile = _nrZile;
		if (this->nrZile > Produs::dimMax)this->nrZile = Produs::dimMax;
		for (int i = 0; i < this->nrZile; i++) {
			this->vanzari[i] = _vanzari[i];
		}
	}
	Produs(int _id, string _denumire) :id(_id) {
		this->denumire = _denumire;
	}

	friend ostream& operator<<(ostream& out, const Produs& p) {
		out << "\nDenumire: " << p.denumire;
		out << "\nStoc: " << p.stoc;
		out << "\nPret: " << p.pret;
		out << "\nNr zile: " << p.nrZile;
		out << "\nVanzari:";
		for (int i = 0; i < p.nrZile; i++) {
			out << p.vanzari[i] << ", ";
		}
		return out;
	}

	Produs& operator+=(int x) {
		if (x < 0) {
			return *this;
		}
		if (x > this->stoc) {
			return *this;
		}
		this->stoc -= x;
		if (this->nrZile == Produs::dimMax) {
			for (int i = 0; i < this->nrZile - 1; i++) {
				this->vanzari[i] = this->vanzari[i + 1];
			}
			this[nrZile--];
		}
		this->vanzari[this->nrZile] = x;
		this->nrZile++;
		return *this;
	}

	operator float() {
		float maxim = 0;
		for (int i = 0; i < this->nrZile; i++) {
			if (maxim < this->vanzari[i])maxim = this->vanzari[i];
		}
		return maxim;
	}

	Produs operator-(int x)const {//operatorii + - : x nu modifica this ul , deci punem const
		//Produs rez = *this;
		Produs rez(this->id, this->denumire);
		rez.stoc = this->stoc;
		rez.pret = this->pret;
		int k = 0;
		for (int i = 0; i < this->nrZile; i++) {
			if (this->vanzari[i] >= x)
				rez.vanzari[k++] = this->vanzari[i];
		}
		rez.nrZile = k;

		return rez;
	}

	Produs& operator=(const Produs& p) {
		//if (this != &p) {//verificam autoasignarea doar cand avem alocare dinamica , pt ca se distruge si al doilea prin autoasignare , el eliminand memoria primului (p1=p1)
		this->denumire = p.denumire;
		this->stoc = p.stoc;
		this->pret = p.pret;
		this->nrZile = p.nrZile;
		for (int i = 0; i < this->nrZile; i++) {
			this->vanzari[i] = p.vanzari[i];
		}
		return *this;
	}

	bool operator==(Produs& p) {
		if (this->id != p.id)
			return false;
		if (this->denumire != p.denumire)
			return false;
		if (this->stoc != p.stoc)
			return false;
		if (this->pret != p.pret)
			return false;
		if (this->nrZile != p.nrZile)
			return false;
		//if (this->vanzari != p.vanzari) nu facem asa pt ca se compara practic doua adrese si mereu sunt diferite pt ca e alocare statica
			//return false;
		for (int i = 0; i < this->nrZile; i++) {
			if (this->vanzari[i] != p.vanzari[i])
				return false;
		}
		return true;
	}
};
const int Produs::dimMax = 30;
int main() {
	int v[] = { 5,3,8 };
	Produs p1(12, "Pix", 100, 2.5, v, 3);
	Produs p2(13, "Caiet");//produs nou, fara stoc, pret si vanzari inregistrate

	cout << p1 << p2;

	cout << "\n------------";
	p1 += 7; //se inregistreaza vanzarea zilei urmatoare, in limita stocului disponibil
	cout << p1;

	float vanzareMaxima = p1;
	cout << "\nVanzare maxima: " << vanzareMaxima;

	p2 = p1 - 7;//se elimina toate vanzarile sub 7
	cout << p1;
	cout << p2;

	if (p1 == p2) {
		cout << "\n Obiectele sunt identice";
	}
	else cout << "\nInvers";
	//sa se verifice
	Produs p3(p2);
	cout << endl << (p3 == p2);
	return 0;
}
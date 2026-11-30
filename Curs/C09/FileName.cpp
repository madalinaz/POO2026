#include<iostream>
using namespace std;

class Produs {
	string denumire="";
	int stoc=0;
	float pret=0.0f;

public:
	Produs(){ }

	Produs(string _denumire, int _stoc, float _pret) {
		this->denumire = _denumire;
		this->stoc = _stoc;
		this->pret = _pret;
	}

	void afisare() const{
		cout << "\nDenumire: " << this->denumire
			<< ", stoc: " << this->stoc
			<< ", pret: " << this->pret;
	}

	float operator+(float x) const{
		return this->pret + x;
	}

	Produs operator-(float x)const {
		Produs rez = *this;
		rez.pret -= x;
		return rez;
	}

	explicit operator float() const {
		return this->pret;
	}

	friend float operator+(float x, const Produs& p);

	friend ostream& operator<<(ostream& out, const Produs& p) {
		out << "\nDenumire: " << p.denumire
			<< ", stoc: " << p.stoc
			<< ", pret: " << p.pret;
		//p.afisare();
		return out;
	}
};

float operator+(float x, const Produs& p) {
	return x + p.pret;
	//return x + p.getPret();
	//return p.operator+(x);
	//return p + x;
}



int main() {
	Produs p1("stilou", 10, 450);

	float pret;
	//p1 += 100.0f;
	pret = p1 + 100.0f; //Produs + float
	cout << "\nPret= " << pret;
	p1.afisare();

	Produs rez;
	rez = p1 - 100.0f;
	rez.afisare();

	pret = 100.0f + p1;
	cout << endl << pret;

	float pretNou = (float)p1;//op unar
	int stoc = (int)(float)p1;

	//string denumireNoua = p1;//cast implicit
	cout << p1;//ostream << Produs
	//cout este obj de tipul ostream

//comparatii ==; <=
// ! (negatie)
// += / -=
// +
// ++ (pre si post)
// >> si <<
// []
// cast/conversie
//friend
	//operator functie ()
}
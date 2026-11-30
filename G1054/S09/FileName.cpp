#include<iostream>
#include<string>
using namespace std;

class Produs {
	string denumire = "-";
	float pret = 0;
	int stoc = 0;

public:
	Produs(string _denumire, float _pret, int _stoc) {
		this->denumire = _denumire;
		if (_pret > 0) {
			this->pret = _pret;
		}
		if (_stoc > 0) {
			this->stoc = _stoc;
		}
	}

	Produs() {

	}

	void afisare() {
		cout << "\nProdus " << this->denumire << ", pret " << this->pret << ", stoc " << this->stoc;
	}

	bool operator>(int x) const {
		/*if (this->pret > x) {
			return true;
		}
		else {
			return false;
		}*/
		return this->pret > x;
	}


	Produs& operator+=(int x) {
		this->stoc += x;
		return *this;
	}

	Produs& operator+=(const Produs& p) {
		//this->stoc += p.stoc;
		//this->operator+=(p.stoc);
		*this += p.stoc;
		return *this;
	}

	//forma de preincrementare
	Produs& operator++() {
		this->stoc++;
		return *this;
	}

	//forma de postincrementare
	Produs operator++(int) {
		Produs copie = *this;
		this->stoc++;
		return copie;
	}

	bool operator!() const {
		return this->stoc == 0;
	}

	//conversie implicita 
	explicit operator float() const { //functie de ceea ce returneaza, orice metoda primeste this, returneaza ce declar adica float 
		return this->pret;
	}

	//cast explicit la string , EXAMEN INTOTDEANA SA PUN EXPLICIT LA CAST CA NU POATE FI FOLOSITA SI INPLICIT IN SITUATII IN CARE NU MA ASTEPT
	explicit operator string() { //+ adica la string concatenare  
		return this->denumire + ", " + to_string(this->pret) + ", " + to_string(this->stoc);
	}

	Produs operator+(const Produs& p) const {
		Produs rez;
		rez.denumire = this->denumire + " - " + p.denumire;
		rez.pret = (this->pret + p.pret) * 0.9f;
		rez.stoc = this->stoc;
		if (p.stoc < this->stoc) {
			rez.stoc = p.stoc;
		}
		return rez;
	}

	char operator[](int index) const {
		return this->denumire[index];
	}

	bool operator>(int x) {
		return this->pret > x;
	}

	friend ostream& operator<<(ostream& out, const Produs& p); // friend ajuta sa avem acces la zona privata in afara clasei 
	friend float operator+(float x, Produs p);
	friend istream& operator>>(istream& in, Produs& p);
};

ostream& operator<<(ostream& out, const Produs& p) {
	out << "\nProdus " << p.denumire << ", pret " << p.pret << ", stoc " << p.stoc;
	return out;
}

float operator+(float x, Produs p) {
	float rez;
	rez = x + p.pret;
	return rez;
}


istream& operator>>(istream& in, Produs& p) {
	//daca clasa produs are si alocare dinamica , aici dezalocam cand e cazul de alocare dinamica
	cout << "\nIntroduceti denumirea: ";
	in >> p.denumire;
	cout << "Introduceti pretul: ";
	in >> p.pret;
	cout << "Introduceti stocul: ";
	in >> p.stoc;
	return in;
}

bool operator>=(int x, const Produs& p) {
	return !(p > x);
}

int main() {
	Produs p1("stilou", 450, 10);
	p1.afisare();
	Produs p2 = p1;
	p2.afisare();
	Produs p3;
	p3 = p2;
	p3.afisare();

	p1 = p3 = p2;
	p1.afisare();

	if (p1 > 10) {
		cout << "\nPretul este mai mare ca 10";
	}
	else {
		cout << "\nAltceva";
	}
	// o sa aduag 5 la stoc 
	p1 += 5;
	p1.afisare();

	p1 = p2 += 10;
	p1 += p2 += 10;// Produs += Produs

	p1.afisare();
	++p1;
	p1.afisare();
	cout << "\n-----------++--------";
	p2 = ++p1;
	p2.afisare();
	p1.afisare();
	p2 = p1++;
	p2.afisare();
	p1.afisare();

	//int x = 2, y = 10;
	//x = !y; //x = false => x=0
	//if(!y)
	//	cout<<"\ndaca y NU exista (adica daca este zero)"

	if (!p1) {
		cout << "\nCeva";
	}
	else {
		cout << "\nAltceva";
	}

	float pret;
	pret = (float)p1; //conversie, cast la float
	cout << endl << pret;
	string s = (string)p1; //exhivalent toString din java 
	cout << endl << s;
	//int stoc = (int)p1;

	p1 = p2 + p3; //produs de tip fuziune, luam 2 produse care amandoua sa formeze ceva nou
	p1.afisare();

	char c = p1[2];
	cout << endl << c;
	//p1[2] = 'd'; 
	//p1.afisare(); //incapsularea, polimorfism, cele 4 principii ale programului 

	cout << p1; //ostream << Produs , poate fi supraincarncat printr-o metoda a clasei? Nu 

	//pretul = 10, p1.pret = 20, adica suma sa ajunga 30 
	pret = pret + p1;
	cout << endl << pret;

	cin >> p1; //istream >> Produs 
	cout << p1;

	if (p1 > 10) {
		cout << "\nP1 are stoc > 10";
	}
	else {
		cout << "\nInvers";
	}

	if (20 >= p2) {
		cout << "\nA";
	}
	else {
		cout << "\B";
	}
	return 0;
}


//if (p1>10) 
//cout << "p1 are... > 10 
//asta a dat odata la examen 
//if(20 >= p2)
//cout << Exista cel mult 20 de buc de p2 
//fara friend, fara get
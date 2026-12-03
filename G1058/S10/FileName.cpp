#include<iostream>
using namespace std;

class A {
	const int cod;
	string nume;

public:
	A(int _cod, string _nume):cod(_cod) {
		this->nume = _nume;
	}
};

class B {
	int cod;
	int v[5];

public:
	B(int _cod, int _v[5]) {
		this->cod = _cod;
		for (int i = 0; i < 5; i++)
			this->v[i] = _v[i];
	}
};

class Angajat {
	const int cod;
	string nume="-";
	float salariu = 0.0f;
	int oreSuplimentare[12];
	int nrLuni=0;
	const int nrMaximLuni = 12;

public:
	Angajat(int _cod, string _nume, float _salariu, int _oreSuplimentare[12], int _nrLuni):cod(_cod) {
		this->nume = _nume;
		this->salariu = _salariu;
		this->nrLuni = _nrLuni;
		for (int i = 0; i < this->nrLuni; i++) {
			this->oreSuplimentare[i] = _oreSuplimentare[i];
		}
	}

	Angajat(int _cod, string _nume, float _salariu):cod(_cod) {
		this->nume = _nume;
		this->salariu = _salariu;
	}

	Angajat& operator=(const Angajat& a) {
		this->nume = a.nume;
		this->salariu = a.salariu;
		this->nrLuni = a.nrLuni;
		for (int i = 0; i < this->nrLuni; i++) {
			this->oreSuplimentare[i] = a.oreSuplimentare[i];
		}
		return *this;
	}

	explicit operator float() const{
		float total = 0;
		for (int i = 0; i < this->nrLuni; i++)
			total += this->oreSuplimentare[i];
		if (this->nrLuni > 0)
			return total / this->nrLuni;
		return 0;
	}

	int operator[](int index) {
		if (index >= 0 && index < this->nrLuni) {
			return this->oreSuplimentare[index];
		} 
		return -1;
	}

	int operator()(int li, int ls) {
		int ct = 0;
		for (int i = 0; i < this->nrLuni; i++) {
			if (this->oreSuplimentare[i] >= li && this->oreSuplimentare[i] <= ls)
				ct++;
		}
		return ct;
	}

	bool operator()(Angajat v[], int n) {
		for (int i = 0; i < n; i++)
			if (this->cod == v[i].cod)
				return true;
		return false;
	}


	friend ostream& operator<<(ostream& out, const Angajat& a);

	friend istream& operator>>(istream& in, Angajat& a);
};

istream& operator>>(istream& in, Angajat& a) {
	cout << "\nIntroduceti nume: ";
	in >> a.nume;
	cout << "\nIntroduceti salariu: ";
	in >> a.salariu;
	cout << "\nIntroduceti nr luni: ";
	int x;
	in >> x;
	if (x < 0)
		x = 0;
	if (x > 12)
		x = 12;
	a.nrLuni = x;
	cout << "\nIntroduceti ore suplimentare: ";
	for (int i = 0; i < a.nrLuni; i++)
		in >> a.oreSuplimentare[i];
	return in;
}

ostream& operator<<(ostream& out, const Angajat& a) {
	out << "\nCod: " << a.cod;
	out << "\nNume: " << a.nume;
	out << "\nSalariu:" << a.salariu;
	out << "\nNr luni: " << a.nrLuni;
	out << "\nOre suplimentare: ";
	for (int i = 0; i < a.nrLuni; i++)
		out << a.oreSuplimentare[i] << " ";
	return out;
}

int main() {
	int ore[] = { 10, 0, 6, 12 };
	Angajat a1(120, "Costachescu", 12000, ore, 4);
	cout << a1;
	Angajat a2(121, "Ionescu", 9000); //angajat fara ore suplimentare inregistrate
	cout << a1 << a2;
	//cast
	float medieOreSuplimentare = (float)a1;
	cout << endl << "Medie ore suplimentare: " << medieOreSuplimentare;
	/*int x = a1 + 10;*/
	
	//operator index
	int nrOre = a1[3];//valoarea de pe poz 3 din vector
	if (nrOre != -1)
		cout << "\nNr ore suplimentare pe poz 3: " << nrOre;
	else
		cout << "\nPozitia NU este valida";
	
	//cin
	//cin >> a1;
	cout << a1;

	//operator functie
	//a1 += 10;
	//a1(10);//intre paranteze se trimit toti ceilalti operanzi
	//a1.operator()(10);

	Angajat v[] = { a1,a2 };
	int nrLuni = a1(5, 10);
	cout << "\nnr luni intre li si ls: " << nrLuni;
	bool gasit = a1(v, 2);
	cout << "\nEste a1 in vector?: " << gasit;

	cout << a1 << a2;
	a2 = a1;
	cout << a1 << a2;
	
	//testare clasa A (are membru const si vreau sa vad daca cere implementare la op=)
	A aa1(12,"Gigel");
	A aa2(13, "Costel");
	A aa3(aa2);
	//aa2 = aa1;

	//testare clasa B(are un vector static si vreau sa vad daca cere implementare la op=)
	int vv[] = { 1,2,3,4,5 };
	B bb1(12, vv);
	B bb2(13, vv);
	B bb3(bb2);
	bb1 = bb2;

	//TO DO ->cum pot sa citesc si codul(const) unui angajat prin intermediul operatorului >>???
	/*Angajat* pa;
	cin >> pa;*/

	//TO DO 2 ->operator index care poate fi folosit si cu rol de cautare in context de colectie de valori unice
	//avem un vector de coduri unice/angajati si vreau sa aflu pozitia unui angajat
	//int pozitie = a["Popescu Ionel"];
}
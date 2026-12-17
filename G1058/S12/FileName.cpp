
#include <iostream>
#include <string>
using namespace std;


class Angajat {
protected: //public doar in clasa care o mosteneste, in rest private
	const int marca;
	string nume;
	int nrLuni;
	float* salarii;

public:
	Angajat() :marca(0) {
		cout << "\nAngajat()";
		this->nume = "Anonim";
		this->nrLuni = 0;
		this->salarii = nullptr;
	}

	Angajat(int _marca, string _nume, int _nrLuni, float* _salarii) :marca(_marca) {
		cout << "\nAngajat(parametri)";
		this->nume = _nume;
		if (_nrLuni > 0 && _salarii != nullptr) {
			this->nrLuni = _nrLuni;
			this->salarii = new float[_nrLuni];
			for (int i = 0; i < _nrLuni; i++)
				this->salarii[i] = _salarii[i];
		}
		else {
			this->nrLuni = 0;
			this->salarii = nullptr;
		}
	}

	Angajat(const Angajat& a) :marca(a.marca) {
		cout << "\nAngajat(const Angajat&)";
		this->nume = a.nume;
		if (a.nrLuni > 0 && a.salarii != nullptr) {
			this->nrLuni = a.nrLuni;
			this->salarii = new float[a.nrLuni];
			for (int i = 0; i < a.nrLuni; i++)
				this->salarii[i] = a.salarii[i];
		}
		else {
			this->nrLuni = 0;
			this->salarii = nullptr;
		}
	}

	Angajat& operator=(const Angajat& a) {
		if (this != &a) {
			delete[] this->salarii;
			//marca este constanta si nu se copiaza
			this->nume = a.nume;
			if (a.nrLuni > 0 && a.salarii != nullptr) {
				this->nrLuni = a.nrLuni;
				this->salarii = new float[a.nrLuni];
				for (int i = 0; i < a.nrLuni; i++)
					this->salarii[i] = a.salarii[i];
			}
			else {
				this->nrLuni = 0;
				this->salarii = nullptr;
			}
		}
		return *this;
	}

	~Angajat() {
		cout << "\n~Angajat()";
		delete[] this->salarii;
		this->salarii = nullptr;
	}

	string getNume() { return this->nume; }

	float venitTotal() {
		float suma = 0;
		for (int i = 0; i < this->nrLuni; i++)
			suma += this->salarii[i];
		return suma;
	}

	friend ostream& operator<<(ostream& out, const Angajat& a) {
		out << "\nMarca: " << a.marca << " | Nume: " << a.nume << " | Salarii: ";
		for (int i = 0; i < a.nrLuni; i++)
			out << a.salarii[i] << " ";
		return out;
	}
};


//class Manager : public Angajat {
//    float bonusLunar = 0;
//    int nrSubordonati = 0;
//    string* subordonati = nullptr;
//
//public:
//    Manager() {
//        cout << "\nManager()";
//    }
//
//    Manager(int _marca, string _nume, int _nrLuni, float* _salarii, float _bonusLunar, int _nrSubordonati, string* _subordonati) :Angajat(_marca, _nume, _nrLuni, _salarii) {
//        cout << "\nManager(toti param)";
//        this->bonusLunar = _bonusLunar;
//        if (_nrSubordonati > 0 && _subordonati != nullptr) {
//            this->nrSubordonati = _nrSubordonati;
//            this->subordonati = new string[this->nrSubordonati];
//            for (int i = 0; i < this->nrSubordonati; i++) {
//                this->subordonati[i] = _subordonati[i];
//            }
//        }
//    }
//};

//manager is a angajat
//Angajat e clasa de baza/parinte
//Manager e clasa derivata/copil

class Manager : public Angajat {
	float bonusLunar = 0;
	int nrSubordonati = 0;
	string* subordonati = nullptr;
public:
	Manager() {
		cout << "\n Manager()";

	}
	Manager(int _marca, string _nume, int _nrLuni, float* _salarii, float _bonusLunar, int _nrSubordonati, string* _subordonati) : Angajat(_marca, _nume, _nrLuni, _salarii) {
		cout << "\n Manager(cu param)";
		this->bonusLunar = _bonusLunar;
		if (_subordonati != nullptr && _nrSubordonati > 0) {
			this->nrSubordonati = _nrSubordonati;
			this->subordonati = new string[this->nrSubordonati];
			for (int i = 0; i < this->nrSubordonati; i++) {
				this->subordonati[i] = _subordonati[i];
			}
		}
	}

	Manager(const Angajat& _a, float _bonusLunar, int _nrSubordonati, string* _subordonati) :Angajat(_a) {
		cout << "\n Manager(angajat+param)";
		this->bonusLunar = _bonusLunar;
		if (_subordonati != nullptr && _nrSubordonati > 0) {
			this->nrSubordonati = _nrSubordonati;
			this->subordonati = new string[this->nrSubordonati];
			for (int i = 0; i < this->nrSubordonati; i++) {
				this->subordonati[i] = _subordonati[i];
			}
		}

	}

	Manager(const Manager& m) :Angajat(m) {//upcast implicit->contextul cere ca un manager sa fie limitat la un angajat
		cout << "\n Manager(const Manager& m)- copy";
		this->bonusLunar = m.bonusLunar;
		if (m.subordonati != nullptr && m.nrSubordonati > 0) {
			this->nrSubordonati = m.nrSubordonati;
			this->subordonati = new string[this->nrSubordonati];
			for (int i = 0; i < this->nrSubordonati; i++) {
				this->subordonati[i] = m.subordonati[i];
			}
		}

	}

	//TO DO  clasa de baza are alocare dinamica, clasa derivata NU, trebuie operator= in clasa derivata?
	Manager& operator=(const Manager& m) {
		if (this != &m) {//verificare de autoasignare->ca sa nu crape
			//apelam omolog din clasa de baza
			Angajat::operator=(m);//apelam operator= din Angajat,cu obiectul m in upcast implicit 
			delete[]this->subordonati;
			this->subordonati = nullptr;

			this->bonusLunar = m.bonusLunar;
			if (m.subordonati != nullptr && m.nrSubordonati > 0) {
				this->nrSubordonati = m.nrSubordonati;
				this->subordonati = new string[this->nrSubordonati];
				for (int i = 0; i < this->nrSubordonati; i++) {
					this->subordonati[i] = m.subordonati[i];
				}
			}
			else {
				this->nrSubordonati = 0;
				this->subordonati = nullptr;
			}//to do : de ce trb else?
		}
		return *this;
	}

	~Manager() {
		cout << "\n ~Manager()";
		delete[]this->subordonati;
		this->subordonati = nullptr;
	}

	friend ostream& operator<<(ostream& out, const Manager& m) { //se pune friend->primul operand nu e de tipul clasei
		out << (Angajat&)m;//cast explicit(prin valoare sau prin referinta) la Angajat!!!!->nu folosim operatorul de rezolutie aici PENTRU CA NU E O METODA A CLASEI
		//se creeaza un obiect, care se si distruge ulterior(ptc am transmis prin valoare)
		//daca punem upcast prin referinta(&), se duce la adresa respectiva
		out << "\n Bonus lunar: " << m.bonusLunar;
		out << "\n Nr subordonati: " << m.nrSubordonati;
		out << "\n Subordonati: ";
		for (int i = 0; i < m.nrSubordonati; i++) {
			out << m.subordonati[i] << " ";
		}

		return out;
	}
	float venitTotal() {
		float total = 0;
		total += Angajat::venitTotal();//reutilizare cod!!
		total += this->bonusLunar * this->nrLuni;
		return total;
	}
};

//to do home
//o clasa care e in relatie si de has a si de is a cu o alta clasa
//clasa companie in relatie de has a cu clasele din proiect
//o metoda calcul fond salarii pt toti angajatii(sau manageri)
int main() {
	float salarii[] = { 100,200,300 };
	string echipa[] = { "Costel","Marcel","Dorel" };
	//relatia intre constructori

	Manager m1;
	Angajat a1(123, "Gigel", 3, salarii);
	Manager m2(150, "Maria", 2, salarii, 100, 3, echipa);
	Manager m3(a1, 100, 3, echipa);
	Manager m4 = m3;

	m1 = m4;

	//operator<<(fc globala)
	cout << "\n------------op<<------------";
	cout << m1;
	cout << "\n------------op<<------------";
	//mosteniri la nivel de operatori + meth de prelucrare
	Angajat a4 = m3;//upcast+copy constructor din Angajat
	cout << "\n Nume angajat:" << a1.getNume();
	cout << "\n Nume manager:" << m3.getNume();//mosteneste metoda
	cout << "\n Nume angajat(fost manager):" << a4.getNume();

	cout << "\nVenit total angajat: " << a1.venitTotal();
	cout << "\n Venit total manager: " << m3.venitTotal();
	cout << "\n venit total angajat(fost manager): " << a4.venitTotal();

	//rel intre desctructori
	//upcast

	//modelare a unei colectii de angajati (la niv de companie avem angajati precum si manageri), vrem sa calculam fondul total de salarii alocat pentru toti angajatii, indiferent de tipul lor
	return 0;
}

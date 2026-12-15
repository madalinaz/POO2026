
#include <iostream>
#include <string>
using namespace std;


class Angajat {
protected: 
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
        cout << "\noperator= (Angajat)";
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


class Manager : public Angajat {               
    float bonusLunar =0;
    int nrSubordonati =0;
    string* subordonati =nullptr;    

public:
    Manager() {
        cout << "\nManager()";
    }

    Manager(int _marca, string _nume, int _nrLuni, float* _salarii, float _bonusLunar, int _nrSubordonati, string* _subordonati):Angajat(_marca,_nume,_nrLuni, _salarii) {
        cout << "\nManager(toti param)";
        this->bonusLunar = _bonusLunar;
        if (_nrSubordonati > 0 && _subordonati != nullptr) {
            this->nrSubordonati = _nrSubordonati;
            this->subordonati = new string[this->nrSubordonati];
            for (int i = 0; i < this->nrSubordonati; i++) {
                this->subordonati[i] = _subordonati[i];
            }
        }
    }

    Manager(Angajat _a, float _bonusLunar, int _nrSubordonati, string* _subordonati):Angajat(_a) {
        cout << "\nManager(Angajat + restul param)";
        this->bonusLunar = _bonusLunar;
        if (_nrSubordonati > 0 && _subordonati != nullptr) {
            this->nrSubordonati = _nrSubordonati;
            this->subordonati = new string[this->nrSubordonati];
            for (int i = 0; i < this->nrSubordonati; i++) {
                this->subordonati[i] = _subordonati[i];
            }
        }
    }

    Manager(const Manager& m):Angajat(m) {
        cout << "\nManager(const Manager& m)";
        this->bonusLunar = m.bonusLunar;
        if (m.nrSubordonati > 0 && m.subordonati != nullptr) {
            this->nrSubordonati = m.nrSubordonati;
            this->subordonati = new string[this->nrSubordonati];
            for (int i = 0; i < this->nrSubordonati; i++) {
                this->subordonati[i] = m.subordonati[i];
            }
        }
    }

    Manager& operator=(const Manager& m) {
        cout << "\noperator= (Manager)";
        if (this!=&m) {
            Angajat::operator=(m);//upcast implicit
            delete[] this->subordonati;
            this->subordonati = nullptr;
            this->bonusLunar = m.bonusLunar;
            if (m.nrSubordonati > 0 && m.subordonati != nullptr) {
                this->nrSubordonati = m.nrSubordonati;
                this->subordonati = new string[this->nrSubordonati];
                for (int i = 0; i < this->nrSubordonati; i++) {
                    this->subordonati[i] = m.subordonati[i];
                }
            }
            else {
                this->nrSubordonati = 0;
                this->subordonati = nullptr;
            }
        }
        return *this;
    }

    ~Manager() {
        cout << "\n~Manager()";
        delete[] this->subordonati;
        this->subordonati = nullptr;
    }

    friend ostream& operator<<(ostream& out, const Manager& m) {
        out << (Angajat&)m;//cast explicit prin referinta la Angajat
        out << "\nBonus lunar: " << m.bonusLunar;
        out << ", nr subordonati: " << m.nrSubordonati;
        out << ", subordonati: ";
        for (int i = 0; i < m.nrSubordonati; i++) {
            out << m.subordonati[i] << " ";
        }
        return out;
    }

    float venitTotal() {
        float venit = 0;
        venit = Angajat::venitTotal();
        venit += this->bonusLunar * this->nrLuni;
        return venit;
    }
};

int main() {
    float salarii[] = { 8000, 8000, 8500 };
    string echipa[] = { "Ana", "Ion" };

    cout << "\n===== ordinea constructorilor =====";
    Angajat a1(123, "Gigel", 3, salarii);
    cout << a1;
    Manager m1(123, "Gigel", 3, salarii, 1000, 2, echipa);
    Manager m2(a1, 1000, 2, echipa);
    Manager m3;

    cout << "\n\n===== copiere si atribuire =====";
    Manager m4 = m2;
    m3 = m2;

    cout << "\n\n===== operator<< =====";
    cout << m3;

    cout << "\n\n===== redefinire calcul salariu =====";
    cout << "\nAfisare nume: " << m3.getNume();

    cout << "\nVenit total angajat: " << a1.venitTotal();
    cout << "\nVenit total manager: " << m3.venitTotal();
    Angajat a2 = m3;
    cout << "\nVenit total angajat din fost manager: " << a2.venitTotal();

    cout << "\n\n===== Colectie de Angajati =====";
    Angajat colectie[10];
    int nrAngajati = 3;
    //2 angajati + 1 manager
    colectie[0] = a1;
    colectie[1] = a2;
    colectie[2] = m3;

    //care este fondul de salarii necesar pentru toti angajatii?
    float fondSalarii = 0;
    for (int i = 0; i < nrAngajati; i++) {
        fondSalarii += colectie[i].venitTotal();
    }
    cout << "\nFond salarii obiecte: " << fondSalarii;

    cout << "\n\n===== Colectie de Angajati* =====";
    Angajat* colectieP[10];
    colectieP[0] = &a1;
    colectieP[1] = &a2;
    colectieP[2] = &m3;
    fondSalarii = 0;
    for (int i = 0; i < nrAngajati; i++) {
        fondSalarii += colectieP[i]->venitTotal();
    }
    cout << "\nFond salarii pointeri: " << fondSalarii;

    cout << "\n\n===== Distrugere (ordine inversa) =====";
    return 0;
}

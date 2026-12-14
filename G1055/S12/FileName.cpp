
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
};

int main() {
    float salarii[] = { 8000, 8000, 8500 };
    string echipa[] = { "Ana", "Ion" };

    cout << "\n===== ordinea constructorilor =====";
    Angajat a1(123, "Gigel", 3, salarii);
    cout << a1;
    Manager m1(123, "Gigel", 3, salarii, 1000, 2, echipa);


    cout << "\n\n===== copiere si atribuire =====";

    cout << "\n\n===== redefinire calcul salariu =====";

    cout << "\n\n===== upcasting =====";

    cout << "\n\n===== Distrugere (ordine inversa) =====";
    return 0;
}

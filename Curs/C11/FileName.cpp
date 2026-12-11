#include<iostream>
using namespace std;

class Baza {
public:
	int x=1;
	Baza(int _x) {
		cout << "\nConstructor Baza";
		this->x = _x;
	}

	Baza(const Baza& b) {
		this->x = b.x;
	}

	Baza& operator=(const Baza& b) {
		this->x = b.x;
		return *this;
	}
};



class Derivata : public Baza{
	int y;
	int x;
public:

	Derivata(int _x, int _y):Baza(_x) {
		this->y = _y;
		cout << "\nConstructor Derivata";
	}

	Derivata(const Derivata& d):Baza(d) {
		this->y = d.y;
	}

	Derivata& operator=(const Derivata& d) {
		Baza::operator=(d);
		this->Derivata::x = d.Derivata::x;
		this->y = d.y;
		return *this;
	}

	void f() {
		this->x = 5;//x-ul din derivata (DAR DE CE????)
		this->Derivata::x = 7;//x-ul din derivata
		this->Baza::x = 10;
	}
};


int main() {
	Derivata d(4,2);
	d.f();
	Baza b(2);
	
	return 0;

	//upcast
	b = d;
	//downcast
	//d = b;

	Baza* pb = new Baza(2);
	Derivata* pd = new Derivata(4, 4);
	pb = pd;//upcast pe pointeri
	//pd = pb; //downcast -> DE CE NU MERGE DOWNCAST PE POINTERI???


}
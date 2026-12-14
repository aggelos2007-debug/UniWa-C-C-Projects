#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

class Xarths {
    private:
        string periexomeno;
    public:
        Xarths();
        Xarths(string p);
        void emfanise() const;
        string getPeriexomeno() const;
};

Xarths::Xarths() { periexomeno = ""; }
Xarths::Xarths(string p) { periexomeno = p; }
void Xarths::emfanise() const { cout << periexomeno; }
string Xarths::getPeriexomeno() const { return periexomeno; }

class Diaxeiristis {
    private:
        Xarths* xartes;
        int plithos;
        int xwritikotita;
        void megalwse();
    public:
        Diaxeiristis();
        Diaxeiristis(const Diaxeiristis &other);
        Diaxeiristis& operator=(const Diaxeiristis &other);
        ~Diaxeiristis();
        void diavaseApoArxeio(string onoma);
        void emfanise(int aa) const;
        Xarths epistrofi(int aa) const;
        Xarths tyxaios() const;
        int getPlithos() const;
};

void Diaxeiristis::megalwse() {
    xwritikotita = xwritikotita * 2;
    Xarths *neos = new Xarths[xwritikotita];
    for (int i = 0; i < plithos; i++) {
        neos[i] = xartes[i];
    }
    delete[] xartes;
    xartes = neos;
}

Diaxeiristis::Diaxeiristis() {
    xwritikoitita = 4;
    plithos = 0;
    xartes = new Xarths[xwritikotita];
}

Diaxeiristis::Diaxeiristis(const Diaxeiristis &other) {
    xwritikotita = other.xwritikotita;
    plithos = other.plithos;
    xartes = new Xartes[xwritikotita];
    for (int i = 0; i < plithos; i++) {
        xartes[i] = other.xartes[i];
    }
}

Diaxeiristis& Diaxeiristis::operator=(const Diaxeiristis &other) {
    if (this == &other) return *this;
    delete[] xartes;
    xwritikotita = other.xwritikotita;
    plithos = other.plithos;
    xartes = new Xarths[xwritikotita];
    for (int i = 0; i < plithos; i++) {
        xartes[i] = other.xartes[i];
    }
    return *this;
}

Diaxeiristis::~Diaxeiristis() { delete[] xartes; }
int Diaxeiristis::getPlithos() const { return plithos; }

void Diaxeiristis::diavaseApoArxeio(string onoma) {
    ifstream in(onoma.c_str());
    if(!in) {
        throw string("Δεν άνοιξε το αρχείο!");
    }
    string grammh;
    string trexwn = "";
}
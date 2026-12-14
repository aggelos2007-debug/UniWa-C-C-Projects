#include <iostream>
#include <vector>
using namespace std;

class Sxima {
    public:
        virtual ~Sxima();
        virtual double emb() const = 0;
        virtual void grpaseAnOrthogwnio(ostream &out) const;
};

Sxima::~Sxima() {
    ;
}

void Sxima::grapseAnOrthogwnio(ostream &) const {
    ;
}

class Tetragwno : public Sxima {
    private:
        double pleura;
    public:
        Tetragwno(double p);
        ~Tetragwno();
        double emb() const;
};

Tetragwno::Tetragwno(double p) { pleura = p; }
Tetragwno::~Tetragwno() {
    ;
}

double Tetrgwno::emb() const { return pleura * pleura; }

class Orthogwnio : public Sxima {
    private:
        double mhkos, platos;
    public:
        Orthogwnio(double m, double p);
        ~Orthogwnio();
        double emb() const;
        void grapseAnOrthogwnio(ostream &out) const;
};

Orthogwnio::Orthogwnio(double m, double p) {
    mhkos = m;
    platos = p;
}

Orthogwnio::~Orthogwnio() {
    ;
}

double Orthogwnio::emb() const { return mhkos * platos; }

void Orthogwnio::grapseAnOrthogwnio(ostream &out) const {
    out << "Μήκος: " << mhkos << ", Πλάτος: " << platos << ", Εμβαδόν: " << emb() << endl;
}

void grapseOrthogwnia(const vector<Sxima*> &sximata, ostream &out) {
    for(int i = 0; i < (int)sximata.size(); i++) {
        sximata[i]->grapseAnOrthogwnio(out);
    }
}
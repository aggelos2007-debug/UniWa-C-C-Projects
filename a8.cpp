#include <iostream>
#include <cstring>
#include <string>
#include <cstdlib>
#include <fstream>

using namespace std;

template <class T>

class Stoiba {
    private:
        T *data;
        int plithos;
    public:
        Stoiba();
        ~Stoiba();
        void push(const T &inputSt);
        T pop();
        int megethos() const;
        void apothikeusi(const string &fileName) const;
};

template <class T>
Stoiba<T>::Stoiba() {
    data = NULL;
    plithos = 0;
}

template <class T>
Stoiba<T>::~Stoiba() {
    delete[] data;
}

template <class T>
void Stoiba<T>::push(const T &inputSt) {
    T *pinakas = new T[this->plithos + 1];
    for(int i = 0; i <= this->plithos - 1; i++) {
        pinakas[i] = this->data[i];
    }
    pinakas[this->plithos] = inputSt;
    delete[] data;
    data = pinakas;
    this->plithos++;
}

template <class T>
T Stoiba<T>::pop() {
    if(plithos == 0) {
        cout << "H lista einai adeia...\n" << endl;
        return T();
    }
    T *allosPin = new T[this->plithos - 1];
    T korifi = data[this->plithos - 1];
    for(int i = this->plithos - 2; i >= 0; i--) {
        allosPin[i] = this->data[i];
    }
    delete[] data;
    data = allosPin;
    this->plithos--;
    return korifi;
}

template <class T>
int Stoiba<T>::megethos() const {
    return plithos;
}

template <class T>
void Stoiba<T>::apothikeusi(const string &fileName) const {
    ofstream out(fileName.c_str(), ios::out);
    if(!out) {
        cout << "To arxeio den anoije...\n" << endl;
        return;
    }
    for(int i = 0; i <= this->plithos - 1; i++) {
        out << data[i] << endl;
    }
    out.close();
}

class Stoixeia {
    private:
        float ar;
        char *c;
    public:
        Stoixeia();
        Stoixeia(const char *otherXarakt, const float otherAr);
        Stoixeia(const Stoixeia &otherSt);
        ~Stoixeia();
        Stoixeia& operator=(const Stoixeia &alliSt);
        void setAr(float neoAr);
        void setChar(const char *neoC);
        float getAr() const;
        const char* getChar() const;
};

Stoixeia::Stoixeia() {
    ar = 0.0;
    c = new char[1];
    strcpy(c, "");
}

Stoixeia::Stoixeia(const char *otherXarakt, const float otherAr) {
    c = new char[strlen(otherXarakt) + 1];
    strcpy(c, otherXarakt);
    ar = otherAr;
}

Stoixeia::Stoixeia(const Stoixeia &otherSt) {
    c = new char[strlen(otherSt.c) + 1];
    strcpy(c, otherSt.c);
    ar = otherSt.ar;
}

Stoixeia::~Stoixeia() {
    delete[] c;
}

Stoixeia& Stoixeia::operator=(const Stoixeia &alliSt){
    if(this == &alliSt) return *this;
    delete[] c;
    c = new char[strlen(alliSt.c) + 1];
    strcpy(c, alliSt.c);
    ar = alliSt.ar;
    return *this;
}

void Stoixeia::setAr(float neoAr) {
    ar = neoAr;
}

void Stoixeia::setChar(const char *neoC) {
    delete[] c;
    c = new char[strlen(neoC) + 1];
    strcpy(c, neoC);
}

float Stoixeia::getAr() const {
    return ar;
}

const char* Stoixeia::getChar() const{
    return c;
}

ostream& operator<<(ostream& out, const Stoixeia &s) {
    out << s.getAr() << "  " << s.getChar();
    return out;
}

int main() {
    Stoiba<Stoixeia> s;
    Stoixeia st1("Geia", 6.77);
    Stoixeia st2(st1);
    Stoixeia st3("Kosme", 3.14);
    s.push(st2);
    s.push(st3);
    s.push(st1);
    Stoixeia st4("Hee", 7.17);
    s.push(st4);
    cout << "Apth stoiba bghke to stoixeio " << s.pop() << "\n" << endl;
    cout << "To megethos ths stoibas einai: " << s.megethos() << "\n" << endl;
    s.apothikeusi("stoiva.txt");
    return 0;
}
#include <iostream>
#include <cstring>
#include <string>
#include <cstdlib>
#include <fstream>

using namespace std;

struct Eggrafi {
    char *onoma;
    float bathmos;
    Eggrafi();
    Eggrafi(const char *otherOn, float otherBa);
    Eggrafi(const Eggrafi &otherEg);
    ~Eggrafi();
    Eggrafi& operator=(const Eggrafi &alliEg);
};


Eggrafi::Eggrafi() {
    onoma = new char[1];
    strcpy(onoma, "");
    bathmos = 0.0;
}

Eggrafi::Eggrafi(const char *otherOn, float otherBa) {
    onoma = new char[strlen(otherOn) + 1];
    strcpy(onoma, otherOn);
    bathmos = otherBa;
}

Eggrafi::Eggrafi(const Eggrafi &otherEg) {
    onoma = new char[strlen(otherEg.onoma) + 1];
    strcpy(onoma, otherEg.onoma);
    bathmos = otherEg.bathmos;
}

Eggrafi::~Eggrafi() {
    delete[] onoma;
}

Eggrafi& Eggrafi::operator=(const Eggrafi &alliEg) {
    if(this == &alliEg) return *this;
    delete[] onoma;
    onoma = new char[strlen(alliEg.onoma) + 1];
    bathmos = alliEg.bathmos;
    return *this;
}

class Vathmologio {
    private:
        Eggrafi *data;
        int plithos;
    public:
        Vathmologio();
        ~Vathmologio();
        void eisagwgiLista(const char *name);
        void eisagwgiBathmou(const char *otherN, float vathmos);
        void ejagwghCsv(const string &fileName);
};

Vathmologio::Vathmologio() {
    data = NULL;
    plithos = 0;
}

Vathmologio::~Vathmologio() {
    delete[] data;
}

void Vathmologio::eisagwgiLista(const char *name) {
    Eggrafi neos(name, 0.0);
    Eggrafi *temp = new Eggrafi[plithos + 1];
    for(int i = 0; i < plithos; i++) {
        temp[i] = data[i];
    }
    temp[plithos] = neos;
    delete[] data;
    data = temp;
    plithos++;
}

void Vathmologio::eisagwgiBathmou(const char *otherN, float vathmos) {
    for(int i = 0; i < plithos; i++) {
        if(strcmp(data[i].onoma, otherN) == 0) {
            data[i].bathmos = vathmos;
        }
    }  
}

void Vathmologio::ejagwghCsv(const string &fileName) {
    ofstream out(fileName.c_str(), ios::out);
    for(int i = 0; i < plithos; i++) {
        out << data[i].onoma << "," << data[i].bathmos << endl;
    }
    out.close();
}



int main() {
    Vathmologio v;
    v.eisagwgiLista("Giwrgos");
    v.eisagwgiLista("Maria");
    v.eisagwgiBathmou("Giwrgos", 8.9);
    v.eisagwgiBathmou("Maria", 6.7);
    v.ejagwghCsv("vathmologio.csv");
    return 0;
}
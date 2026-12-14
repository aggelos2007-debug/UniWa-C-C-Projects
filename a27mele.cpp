#include <iostream>
using namespace std;

template <class T>
class Pinakas2D {
    private:
        T **data;
        int grammes;
        int sthles;
    public:
        Pinakas2D(int g, int s);
        Pinakas2D(const Pinakas2D<T> &other);
        Pinakas2D<T>& operator=(const Pinakas2D<T> &other);
        ~Pinakas2D();
        void setTimi(int g, int s, T timi);
        T getTimi(int g, int s) const;
        void antikatastasiGrammis(int g, T *nees);
        int getGrammes() const;
        int getSthles() const;
};

template <class T>
Pinakas2D<T>::Pinakas2D(int g, int s) {
    grammes = g;
    sthles = s;
    data = new T*[grammes];
    for(int i = 0; i < grammes; i++) {
        data[i] = new T[sthles];
    }
}

template <class T>
Pinakas2D<T>::Pinakas2D(const Pinakas2D<T> &other) {
    grammes = other.grammes;
    sthles = other.sthles;
    data = new T*[grammes];
    for(int i = 0; i < grammes; i++) {
        data[i] = new T[sthles];
        for(int j = 0; j < sthles; j++) {
            data[i][j] = other.data[i][j];
        }
    }
}

template <class T>
Pinakas2D<T>& Pinakas2D<T>::operator=(const Pinakas2D<T> &other) {
    if(this == &other) return *this;
    for(int i = 0; i < grammes; i++) delete[] data[i];
    delete[] data;
    grammes = other.grammes;
    sthles = other.sthles;
    data = new T*[grammes];
    for(int i = 0; i < grammes; i++) {
        data[i] = new T[sthles];
        for(int i = 0; i < sthles; i++) {
            data[i][j]= other.data[i][j];
        }
    }
    return *this;
}

template <class T>
Pinakas2D<T>::~Pinakas2D() {
    for(int i = 0; i < grammes; i++) delete data[i];
    delete[] data;
}

template <class T>
void Pinakas2D<T>::setTimi(int g, int s, T timi) {
    data[g][s] = timi;
}

template <class T>
T Pinakas2D<T>::getTimi(int g, int s) const {
    return data[g][s];
}

template <class T>
void Pinakas2D<T>::antikatastasiGrammis(int g, T *nees) {
    for(int j = 0; j < sthles; j++) {
        data[g][j] = nees[j];
    }
}

template <class T>
int Pinakas2D<T>::getGrammes() const { return grammes; }
template <class T>
int Pinakas2D<T>::getSthles() const { return sthles; }

int main() {
    Pinakas2D<int> *p = new Pinakas2D<int>(2,3);
    p->setTimi(0, 0 , 10);
    p->setTimi(0, 1, 20);
    p->setTimi(0, 2, 30);
    p->setTimi(1, 0, 40);
    p->setTimi(1, 1, 50);
    p->setTimi(1, 2, 60);
    cout << "Τιμή στη θέση (1,2): " << p->getTimi(1, 2) << endl;
    int *nees = new int[3];
    nees[0] = 7;
    nees[1] = 8;
    nees[2] = 9;
    p->antikatastasiGrammis(0, nees);
    delete[] nees;
    Pinakas2D<int> *antigrafo = new Pinakas2D<int>(*p);
    cout << "Αντίγραφο μετά την αντικατάσταση: " << endl;
    for(int i = 0; i < antigrafo->getGrammes(); i++) {
        for(int j = 0; j < antigrafo->getSthles(); j++) {
            cout << antigrafo->getTimi(i, j) << " ";
        }
        cout << endl;
    }
    delete p;
    delete antigrafo;
    return 0;
}
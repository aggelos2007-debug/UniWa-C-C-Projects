#include <iostream>
#include <cstring>

using namespace std;

template <class T>
class Oura
{
private:
    T *data;
    int size;
    int capacity;
    void megalwse();

public:
    Oura();
    ~Oura();
    Oura(const Oura<T> &other);
    Oura<T> &operator=(const Oura<T> &other);
    void enqueue(const T &x);
    T dequeue();
    int plithos() const;
    bool operator==(const Oura<T> &other) const;
};

template <class T>
void Oura<T>::megalwse()
{
    capacity = capacity * 2;
    T *neos = new T[capacity];
    for (int i = 0; i < size; i++)
    {
        neos[i] = data[i];
    }
    delete[] data;
    data = neos;
}

template <class T>
Oura<T>::Oura()
{
    capacity = 4;
    size = 0;
    data = new T[capacity];
}

template <class T>
Oura<T>::Oura(const Oura<T> &other)
{
    capacity = other.capacity;
    size = other.size;
    data = new T[capacity];
    for (int i = 0; i < size; i++)
    {
        data[i] = other.data[i];
    }
}

template <class T>
Oura<T> &Oura<T>::operator=(const Oura<T> &other)
{
    if (this == &other)
    {
        return *this;
    }
    delete[] data;
    capacity = other.capacity;
    size = other.size;
    data = new T[capacity];
    for (int i = 0; i < size; i++)
    {
        data[i] = other.data[i];
    }
    return *this;
}

template <class T>
Oura<T>::~Oura()
{
    delete[] data;
}

template <class T>
void Oura<T>::enqueue(const T &x)
{
    if (size == capacity)
        megalwse();
    data[size] = x;
    size = size + 1;
}

template <class T>
T Oura<T>::dequeue()
{
    T prwto = data[0];
    for (int i = 0; i < size - 1; i++)
    {
        data[i] = data[i + 1];
    }
    size = size - 1;
    return prwto;
}

template <class T>
int Oura<T>::plithos() const
{
    return size;
}

template <class T>
bool Oura<T>::operator==(const Oura<T> &other) const
{
    if (size != other.size)
        return false;
    for (int i = 0; i < size; i++)
    {
        if (!(data[i] == other.data[i]))
            return false;
    }
    return true;
}

class Stoixeio
{
private:
    int arithmos;
    char *keimeno;

public:
    Stoixeio();
    Stoixeio(int a, const char *k);
    Stoixeio(const Stoixeio &other);
    Stoixeio &operator=(const Stoixeio &other);
    ~Stoixeio();
    bool operator==(const Stoixeio &other) const;
    int getArithmos() const;
    const char *getKeimeno() const;
};

Stoixeio::Stoixeio()
{
    arithmos = 0;
    keimeno = new char[1];
    keimeno[0] = '\0';
}
Stoixeio::Stoixeio(int a, const char *k)
{
    arithmos = a;
    keimeno = new char[strlen(k) + 1];
    strcpy(keimeno, k);
}
Stoixeio::Stoixeio(const Stoixeio &other)
{
    arithmos = other.arithmos;
    keimeno = new char[strlen(other.keimeno) + 1];
    strcpy(keimeno, other.keimeno);
}
Stoixeio &Stoixeio::operator=(const Stoixeio &other)
{
    if (this == &other)
        return *this;
    delete[] keimeno;
    arithmos = other.arithmos;
    keimeno = new char[strlen(other.keimeno) + 1];
    strcpy(keimeno, other.keimeno);
    return *this;
}

Stoixeio::~Stoixeio()
{
    delete[] keimeno;
}

bool Stoixeio::operator==(const Stoixeio &other) const
{
    return arithmos == other.arithmos && strcmp(keimeno, other.keimeno) == 0;
}

int Stoixeio::getArithmos() const { return arithmos; }
const char *Stoixeio::getKeimeno() const { return keimeno; }

int main()
{
    Oura<Stoixeio> *q1 = new Oura<Stoixeio>();
    q1->enqueue(Stoixeio(1, "ένα"));
    q1->enqueue(Stoixeio(2, "δύο"));
    q1->enqueue(Stoixeio(3, "τρία"));
    Oura<Stoixeio> *q2 = new Oura<Stoixeio>();
    q2->enqueue(Stoixeio(1, "ένα"));
    q2->enqueue(Stoixeio(2, "δύο"));
    q2->enqueue(Stoixeio(3, "τρία"));
    Oura<Stoixeio> *q3 = new Oura<Stoixeio>();
    q3->enqueue(Stoixeio(9, "άλλο"));
    cout << "q1 == q2 ?" << (*q1 == *q2 ? "ΝΑΙ" : "ΟΧΙ") << endl;
    cout << "q1 == q3 ?" << (*q1 == *q3 ? "ΝΑΙ" : "ΟΧΙ") << endl;
    cout << "Βγάζω από q1: " << endl;
    while (q1->plithos() > 0)
    {
        Stoixeio x = q1->dequeue();
        cout << x.getArithmos() << " - " << x.getKeimeno() << endl;
    }
    delete q1;
    delete q2;
    delete q3;
    return 0;
}
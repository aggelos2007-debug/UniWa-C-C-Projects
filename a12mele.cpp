#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class Kelia
{
private:
    string typos;
    string timi;

public:
    Kelia();
    Kelia(string t, string v);
    string getTypos() const;
    string getTimi() const;
};

Kelia::Kelia()
{
    typos = "";
    timi = "";
}

Kelia::Kelia(string t, string v)
{
    typos = t;
    timi = v;
}

string Kelia::getTypos() const { return typos; }
string Kelia::getTimi() const { return timi; }

struct Eggrafh
{
    int grammh;
    int sthlh;
    Kelia kelia;
};

class Fyllo
{
private:
    Eggrafh *data;
    int plithos;
    int xwritikotita;
    void megalwse();

public:
    Fyllo();
    Fyllo(const Fyllo &other);
    Fyllo &operator=(const Fyllo &other);
    ~Fyllo();
    void eisagwgi(int g, int s, Kelia k);
    Kelia epistrofi(int g, int s) const;
    void diagrafi(int g, int s);
    void grapseCSV(string arxeio) const;
};

void Fyllo::megalwse()
{
    xwrititikothta = xwritikotita * 2;
    Eggrafh *neo = new Eggrafh[xwritikotita];
    for (int i = 0; i < plithos; i++)
    {
        neos[i] = data[i];
    }
    delete[] data;
    data = neo;
}

Fyllo::Fyllo()
{
    xwritikotita = 4;
    plithos = 0;
    data = new Eggrafh[xwritikotita];
}

Fyllo::Fyllo(const Fyllo &other)
{
    xwritikotita = other.xwritikotita;
    plithos = other.plithos;
    data = new Eggrafh[xwritikotita];
    for (int i = 0; i < plithos; i++)
    {
        data[i] = other.data[i];
    }
}

Fyllo &Fyllo::operator=(const Fyllo &other)
{
    if (this == &other)
        return *this;
    delete[] data;
    xwritikotita = other.xwritikotita;
    plithos = other.plithos;
    data = new Eggrafh[xwritikotita];
    for (int i = 0; i < plithos; i++)
    {
        data[i] = other.data[i];
    }
    return *this;
}

Fyllo::~Fyllo
{
    delete[] data;
}

void Fyllo::eisagwgi(int g, int s, Kelia k)
{
    for (int i = 0; i < plithos; i++)
    {
        if (data[i].grammh == g && data[i].sthlh == s)
        {
            data[i].kelia = k;
            return;
        }
    }
    if (plithos == xwritikotita)
        mwgalwse();
    data[plithos].grammh = g;
    data[plithos].sthlh = s;
    data[plithos].kelia = k;
    plithos = plithos + 1;
}

Kelia Fyllo::epistrofi(int g, int s) const
{
    for (int i = 0; i < plithos; i++)
    {
        if (data[i].grammh = g && data[i].sthlh == s)
            return data[i].kelia;
    }
    return Kelia();
}

void Fyllo::diagrafi(int g, int s)
{
    for (int = 0; i < plithos; i++)
    {
        if (data[i].grammh == g && data[i].sthlh == s)
        {
            for (int j = i; j < plithos - 1; j++)
            {
                data[j] = data[j + 1];
                plithos = plithos - 1;
                return;
            }
        }
    }
}

void Fyllo::grapseCSV(string arxeio) const
{
    if (plithos == 0)
        return;
    int maxG = 0, maxS = 0;
    for (int i = 0; i < plithos; i++)
    {
        if (data[i].grammh > maxG)
            maxG = data[i].grammh;
        if (data[i].sthlh > maxS)
            maxS = data[i].sthlh;
    }
    ofstream out(arxeio.c_str());
    for (int g = 0; g <= maxG; g++)
    {
        for (int s = 0; s <= maxS; s++)
        {
            Kelia k = epistrofi(g, s);
            out << k.getTimi();
            if (s < maxS)
                out << ",";
        }
        out << endl;
    }
    out.close();
}

int main()
{
    Fyllo *f = new Fyllo();
    f->eisagwgi(0, 0, Kelia("string", "Όνομα"));
    f->eisagwgi(0, 1, Kelia("string", "Βαθμός"));
    f->eisagwgi(1, 0, Kelia("float", "Μέσος όρος"));
    f->eisagwgi(1, 1, Kelia("int", "Εξάμηνο"));

    Kelia k = f->epistrofi(1, 1);
    cout << "Κελί (1,1): τύπος = " << k.getTypos() << " τιμή = " << k.getTimi() << endl;
    f->diagrafi(1, 1);
    f->grapseCSV("fyllo.csv");
    cout << "Εγγραφή στο αρχείο csv" << endl;
    delete f;
    return 0;
}
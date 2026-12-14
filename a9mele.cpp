#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class Arxeio
{
private:
    string onoma;

public:
    Arxeio(string on);
    long megethos() const;
    void antigrafh(string proorismos) const;
    void antistrofh(string proorismos) const;
};

Arxeio::Arxeio(string on)
{
    onoma = on;
}

long Arxeio::megethos() const
{
    ifstream in(onoma.c_str(), ios::binary);
    in.seekg(0, ios::end);
    long bytes = (long)in.tellg();
    in.close();
    return bytes;
}

void Arxeio::antigrafh(string proorimos) const
{
    ifstream in(onoma.c_str(), ios::binary);
    ofstream out(proorismos.c_str(), ios::binary);
    char c;
    while (in.get(c))
    {
        out.put(c);
    }
    in.close();
    out.close();
}

void Arxeio::antistrofh(string proorismos) const
{
    long n = megethos();
    char *buffer = new char[n];
    ifstream in(onoma.c_str(), ios::binary);
    in.read(buffer, n);
    in.close();
    ofstream out(proorismos.c_str(), ios::binary);
    for (long i = n - 1; i >= 0; i--)
    {
        out.put(buffer[i]);
    }
    out.close();
    delete[] buffer;
}

int main()
{
    ofstream arxiko("source.txt");
    arxiko << "Hello123";
    arxiko.close();
    Arxeio *a = new Arxeio("source.txt");
    cout << "Megethos: " << a->megethos() << " bytes" << endl;
    a->antigrafh("copy.txt");
    a->antistrofh("reverse.txt");
    cout << "Dhmiourgithikan copy.txt kai reverse.txt" << endl;
    delete a;
    return 0;
}
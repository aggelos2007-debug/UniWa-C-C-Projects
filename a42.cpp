#include <iostream>
#include <string>
#include <fstream>
#include <vector>

using namespace std;

class Mnhmh {
    private:
        vector<string> memTxt;
    public:
        Mnhmh(const string &fileName);
        void deleteLine(int thesi);
        void copyLine(int apo, int prin);
        void eggrafh(ostream &out);
};

Mnhmh::Mnhmh(const string &fileName) {
    ifstream in(fileName.c_str(), ios::in);
    if(!in) {
        cout << "To arxeio den anoije gia diavasma...\n" << endl;
        return;
    }
    string line;
    while(getline(in, line)) {
        memTxt.push_back(line);
    }
    in.close();
}

void Mnhmh::deleteLine(int thesi) {
    memTxt.erase(memTxt.begin() + thesi);
}

void Mnhmh::copyLine(int apo, int prin) {
    string antigrafo = memTxt[apo];
    memTxt.insert(memTxt.begin() + prin, antigrafo);
}

void Mnhmh::eggrafh(ostream &out) {
    for(size_t i = 0; i < memTxt.size(); i++) {
        out << memTxt[i] << endl;
    }
}


int main() {
    ofstream out("mem.txt");
    out << "geianegre" << endl;
    out << "67negroi" << endl;
    out << "fuhnih" << endl;
    out << "pinwpoutses" << endl;
    out << "bigyahuiswatching" << endl;
    out.close();
    Mnhmh m("mem.txt");
    m.deleteLine(4);
    m.copyLine(2, 3);
    m.eggrafh(cout);
    ofstream fout("output.txt");
    m.eggrafh(fout);
    fout.close();
    return 0;
}



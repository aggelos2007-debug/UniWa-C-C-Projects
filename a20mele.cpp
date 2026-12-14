#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

class Labyrinthos {
    private:
        vector<string> xartis;
    public:
        void diavase(string onoma);
        void emfanise(ostream &out) const;
        void tropopoihsi(int r, int c, char ch);
        void apothikeysi(string onoma) const;
        void tyxaiaThesiDiadromou(int &r, int &c) const;
        Labyrinthos symmetrikos() const;
};

void Labyrinthos::diavase(string onoma) {
    ifstream in(onoma.c_str());
    if (!in) throw string("Δεν άνοιξε το αρχείου λαβύρινθου!");
    string grammh;
    while(getline(in, grammh)) {
        xartis.push_back(grammh);
    }
    in.close();
}

void Labyrinthos(ostream &out) const {
    for(int i = 0; i < (int)xartis.size(); i++) {
        out << xartis[i] << endl;
    }
}

void Labyrinthos::tropopoihsi(int r, int c, char ch) {
    xartis[r][c] = ch;
}

void Labyrinthos::apothikeysi(string onoma) const {
    ofstream out(onoma.c_str());
    if(!out) throw string("Δεν άνοιξε το αρχείο γραψίματος!");
    for(int i = 0; i < (int)xartis.size(); i++) {
        out << xartis[i] << "\n";
    }
    out.close();
}

void Labyrinthos::tyxaiaThesiDiadromou(int &r, int &c) const {
    vector<int> grammes;
    vector<int> sthles;
    for(int = 0; i < (int)xartis.size(); i++) {
        for(int j = 0; (int)xartis.size(); j++) {
            if(xartis[i][j] == ' ') {
                grammes.push_back(i);
                sthles.push_back(j);
            }
        }   
    }
    if(grammes.size() == 0) {
        throw string ("Δεν υπάρχει κανένας διάδρομος στον λαβύρινθο!");
    }
    int k = rand() % grammes.size();
    r = grammes[k];
    c = sthles[k];
}

Labyrinthos Labyrinthos::symetrikos() const {
    Labyrinthos neos;
    for(int i = 0; i < (int)xartis.size(); i++) {
        string grammh = xarths[i];
        string antistrofh = "";
        for(int j = grammh.length() - 1; j >= 0; j--) {
            
        }
    }
}
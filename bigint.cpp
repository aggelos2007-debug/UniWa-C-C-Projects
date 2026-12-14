#include <iostream>
#include <cstdlib>
#include <string>
#include <cstring>

using namespace std;

class BigInt {
    private:
        char* arithmos;
    public:
        BigInt();
        BigInt(const int &ar);
        BigInt(const string &strar);
        BigInt(const BigInt &other);
        ~BigInt();
        BigInt& operator=(const BigInt &bgar);
        BigInt operator+(const BigInt &megaAr);
        BigInt operator++(int);
        bool operator>(const BigInt &allosBg);
        const char* CString() const;
        
};

BigInt::BigInt() {
    arithmos = new char[2];
    strcpy(arithmos, "0");
}

BigInt::BigInt(const int &ar) {
    string swsto;
    swsto = to_string(ar);
    arithmos = new char[swsto.length()+1];
    strcpy(arithmos, swsto.c_str());

}

BigInt::BigInt(const string &strar) {
    arithmos = new char[strar.length() + 1];
    strcpy(arithmos, strar.c_str());
}

BigInt::BigInt(const BigInt &other) {
    arithmos = new char[strlen(other.arithmos) + 1];
    strcpy(arithmos, other.arithmos);
}

BigInt::~BigInt() {
    delete[] arithmos;
}

BigInt& BigInt::operator=(const BigInt &bgar){
    if (this == &bgar) return *this;
    delete[] arithmos;
    arithmos = new char[strlen(bgar.arithmos) +1];
    strcpy(arithmos, bgar.arithmos);
    return *this;
}

BigInt BigInt::operator+(const BigInt &megaAr) {
    string olaStr = "";
    int kratoumeno = 0;
    int i = strlen(arithmos) - 1;
    int j = strlen(megaAr.arithmos) - 1;
    while(i >= 0 || j >= 0 || kratoumeno > 0) {
        int arInt;
        int megaArInt;
        if(i >= 0) {
            arInt = arithmos[i] - '0';
        }
        else arInt = 0;
        if(j >= 0) {
            megaArInt = megaAr.arithmos[j] - '0';
        }
        else megaArInt = 0;
        int sum = arInt + megaArInt + kratoumeno;
        int monada = sum % 10;
        kratoumeno = sum / 10;
        string monadaStr = to_string(monada);
        olaStr = olaStr + monadaStr;
        i--;
        j--;
    }
    string olaSwsto = "";
    for(int k = olaStr.length() - 1; k >= 0; k--) {
        olaSwsto = olaSwsto + olaStr[k];
    }
    return BigInt(olaSwsto);
}

BigInt BigInt::operator++(int) {
    BigInt palio = *this;
    *this = *this + BigInt(1);
    return palio;
}

bool BigInt::operator>(const BigInt &allosBg) {
    return strcmp(arithmos, allosBg.arithmos) > 0;
}

const char* BigInt::CString() const {
    return arithmos;
}

int main() {
    BigInt bg("999");
    BigInt dih(67);
    BigInt g("45000");
    BigInt cp(bg);
    BigInt neo;
    neo = bg + BigInt("1");
    cout << "H prosthesi tou bg me to 1 einai: " << neo.CString() << "\n" << endl;
    bg++;
    if(g > bg) {
        cout << "To " << g.CString() << " einai megalutero apo to " << bg.CString() << "...\n" << endl;
    }
    else {
        cout << "To " << bg.CString() << " einai megalutero apo to " << g.CString() << "...\n" << endl;
    }
    cout << "To cp se cstring einai " << cp.CString() << "....\n" << endl;
    return 0;
}
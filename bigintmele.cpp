#include <iostream>
#include <cstring>
#include <string>
using namespace std;

class BigInt {
    private:
        char* psifia;
    public:
        BigInt();
        BigInt(int n);
        BigInt(string s);
        BigInt(const BigInt &other);
        BigInt& operator=(const BigInt &other);
        ~BigInt();
        BigInt operator+(const Big Int &other) const;
        BigInt operator++(int);
        bool operator>(const BigInt &other) const;
        const char* getCString() const;
};

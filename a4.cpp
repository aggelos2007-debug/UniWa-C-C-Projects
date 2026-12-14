#include <iostream>
#include <cstring>
#include <cstdlib>

using namespace std;

class MyString {
    private:
        char* data;
    public:
        MyString();
        MyString(const char *str);
        MyString(const MyString &other);
        ~MyString();
        MyString& operator=(const MyString &alloStr);
        bool operator==(const MyString &cstr) const;
        bool operator!=(const MyString &allo) const;
        bool operator>(const MyString &another) const;
        bool operator<(const MyString &anotherOne) const;
        MyString& operator+=(const char &xarakt);
        const char* CString() const;
        int length() const;
};


MyString::MyString() {
    data = new char[1];
    strcpy(data, "");
}

MyString::MyString(const char *str) {
    data = new char[strlen(str) + 1];
    strcpy(data, str);
}

MyString::MyString(const MyString &other) {
    data = new char[strlen(other.data) + 1];
    strcpy(data, other.data);
}

MyString::~MyString() {
    delete[] data;
}

MyString& MyString::operator=(const MyString &alloStr) {
    if(this == &alloStr) {
        return *this;
    }
    delete[] data;
    data = new char[strlen(alloStr.data) + 1];
    strcpy(data, alloStr.data);
    return *this;
}

bool MyString::operator==(const MyString &cstr) const{
    return strcmp(data, cstr.data) == 0;
}

bool MyString::operator!=(const MyString &allo) const{
    return strcmp(data, allo.data) != 0;
}

bool MyString::operator>(const MyString &another) const{
    return strcmp(data, another.data) > 0;
}

bool MyString::operator<(const MyString &anotherOne) const{
    return strcmp(data, anotherOne.data) < 0;
}

MyString& MyString::operator+=(const char &xarakt) {
    char* pinakas = new char[strlen(data) + 2];
    strcpy(pinakas, data);
    pinakas[strlen(data)] = xarakt;
    pinakas[strlen(data) + 1] = '\0';
    delete[] data;
    data = pinakas;
    return *this;
}

const char* MyString::CString() const {
    return data;
}

int MyString::length() const {
    return (int)strlen(data);
}


int main() {
    MyString d;
    d = "geia";
    MyString d2(d);
    MyString d3;
    d3 = "fuck";
    d3 += 'x';
    MyString d4;
    d4 += 'o';
    if(d3 == d2) {
        cout << "To d3 einai iso me to d2" << endl;
    }
    else if(d3 != d2) {
        cout << "To d3 den einai iso me to d2" << endl;
    }
    if(d4 > d2) {
        cout << "To d4 einai megalutero apo to d2" << endl;
    }
    else if(d4 < d2) {
        cout << "To d2 einai megalutero apo to d4" << endl;
    }
    cout << "To d se CString einai: " << d.CString() << endl;
    cout << "To mhkos tou d3 einai: " << d3.length() << endl;
    return 0;
}
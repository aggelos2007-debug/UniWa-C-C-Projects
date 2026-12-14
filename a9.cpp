#include <iostream>
#include <string>
#include <cstring>
#include <fstream>

using namespace std;

class XeirismosArxeiwn {
    private:
        string fileName;
    public:
        XeirismosArxeiwn(const string &fName);
        long megethos() const;
        void copyFile(const string &otherFile);
        void createFile(const string &newFile);
};


XeirismosArxeiwn::XeirismosArxeiwn(const string &fName) {
    fileName = fName;
}

long XeirismosArxeiwn::megethos() const {
    ifstream in(fileName.c_str(), ios::in | ios::binary);
    if(!in) {
        cout << "To arxeio den anoije...\n" << endl;
        return 0;
    }
    in.seekg(0, ios::end);
    long size = in.tellg();
    in.close();
    return size;
}

void XeirismosArxeiwn::copyFile(const string &otherFile) {
    ifstream in(fileName.c_str(), ios::in | ios::binary);
    ofstream out(otherFile.c_str(), ios::out | ios::binary);
    if(!in) {
        cout << "To arxeio den anoije...\n" << endl;
       return;
    }
    if(!out) {
        cout << "To arxeio den anoije...\n" << endl;
        return;
    }
    char *buffer = new char[this->megethos()];
    in.read(buffer, this->megethos());
    out.write(buffer, this->megethos());
    in.close();
    out.close();
    delete[] buffer;
}

void XeirismosArxeiwn::createFile(const string &newFile) {
    ifstream in(fileName.c_str(), ios::in | ios::binary);
    ofstream out(newFile.c_str(), ios::out | ios::binary);
    if(!in) {
        cout << "To arxeio den anoije...\n" << endl;
        return;
    }
    if(!out) {
        cout << "To arxeio den anoije...\n" << endl;
        return;
    }
    for(int k = this->megethos() - 1; k >= 0; k--) {
        char c;
        in.seekg(k, ios::beg);
        in.get(c);
        out.put(c);
    }
    in.close();
    out.close();
}

int main() {
    XeirismosArxeiwn obj("data.dat");
    cout << "To megethos tou arxeiou se bytes einai : " << obj.megethos() << "\n" << endl;
    obj.copyFile("new.dat");
    obj.copyFile("reversed.dat");
    return 0;
}
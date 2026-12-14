#include <iostream>
#include <cstring>
#include <fstream>
#include <string>
#include <cstdlib>

using namespace std;

class Student {
    private:
        int am;
        char *name;
        int semester;
        bool active;
    public:
        Student();
        Student(int otherAm, const char* otherName, int otherSem, bool otherAct);
        Student(const Student &otherStud);
        ~Student();
        Student& operator=(const Student &allosStud);
        int getAm() const;
        const char* getName() const;
        int getSem() const;
        bool getAct() const;
};


Student* studCsv(const string &fileName, int &plithos);
void printAmName(Student *students, int plithos);


Student::Student() {
    am = 0;
    name = new char[1];
    strcpy(name, "");
    semester = 0;
    active = true;
}

Student::Student(int otherAm, const char* otherName, int otherSem, bool otherAct) {
    am = otherAm;
    name = new char[strlen(otherName) + 1];
    strcpy(name, otherName);
    semester = otherSem;
    active = otherAct;
}

Student::Student(const Student &otherStud) {
    am = otherStud.am;
    name = new char[strlen(otherStud.name) + 1];
    strcpy(name, otherStud.name);
    semester = otherStud.semester;
    active = otherStud.active;
}

Student::~Student() {
    delete[] name;
}

Student& Student::operator=(const Student &allosStud) {
    if(this == &allosStud) return *this;
    am = allosStud.am;
    delete[] name;
    name = new char[strlen(allosStud.name) + 1];
    strcpy(name, allosStud.name);
    semester = allosStud.semester;
    active = allosStud.active;
    return *this;
}

int Student::getAm() const {
    return am;
}

const char* Student::getName() const {
    return name;
}

int Student::getSem() const {
    return semester;
}

bool Student::getAct() const {
    return active;
}

Student* studCsv(const string &fileName, int &plithos) {
    ifstream in(fileName.c_str(), ios::in);
    if(!in) {
        plithos = 0;
        return NULL;
    }
    Student *pinakas = NULL;
    int count = 0;
    string strAm, strNam, strSem, strAct;
    while(getline(in, strAm, ',')) {
        getline(in, strNam, ',');
        getline(in, strSem, ',');
        getline(in, strAct);
        Student neos(stoi(strAm), strNam.c_str(), stoi(strSem), stoi(strAct));
        Student *temp= new Student[count + 1];
        for(int i = 0; i < count; i++) {
            temp[i] = pinakas[i];
        }
        temp[count] = neos;
        delete[] pinakas;
        pinakas = temp;
        count++;
    }
    plithos = count;
    in.close();
    return pinakas;
}

void printAmName(Student *students, int plithos) {
    for(int i = 0; i < plithos; i++) {
        if(students[i].getAct()) {
            cout << "O energos foititis onomazetai " << students[i].getName() << " kai exei AM: " << students[i].getAm() << "\n" << endl;
        }
    }
}

int main() {
    int n = 0;
    Student *students = studCsv("students.csv", n);
    printAmName(students, n);
    delete[] students;
    return 0;
}
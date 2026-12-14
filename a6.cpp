#include <iostream>
#include <cstdlib>
#include <string>

using namespace std;

class Person {
    protected:
        string name;
        string surname;
        string email;
        string code;
    public:
        Person();
        Person(string n, string s, string em, string cd);
        Person(const Person &other);
        virtual ~Person();
        virtual void sendemail() = 0;
        virtual void emfanise();
};

Person::Person() {
    name = "";
    surname = "";
    email = "";
    code = "";
}

Person::Person(string n, string s, string em, string cd) {
    name = n;
    surname = s;
    email = em;
    code = cd;
}

Person::Person(const Person &other) {
    name = other.name;
    surname = other.surname;
    email = other.email;
    code = other.code;
}

Person::~Person() {

}

void Person::emfanise() {
    cout << "To atomo onomazetai " << this->name << " " << this->surname << ", to email tou einai " << this->email << "kai o kwdikos tou einai " << this->code << endl;
}


class Foititis : public Person {
    private:
        int semester;
    public:
        Foititis();
        Foititis(string n, string s, string em, string cd, int sem);
        Foititis(const Foititis &other);
        ~Foititis();
        void emfanise() override;
        void sendemail();
};

Foititis::Foititis() {
    semester = 0;
}

Foititis::Foititis(string n, string s, string em, string cd, int sem) : Person(n, s, em, cd) {
    semester = sem;
    cout << "O foititis ftiaxthke\n";
}

Foititis::Foititis(const Foititis &other) : Person(other) {
    semester = other.semester;
}

Foititis::~Foititis() {
    cout << "O foititis katastrafike...\n";
}

void Foititis::emfanise() {
    cout << "O foititis onomazetai: " << this->name << " " << this->surname << " exei kwdiko " << this->code << " kai brisketai sto " << this->semester << " ejamhno" <<endl;
}

void Foititis::sendemail() {
    cout << "To email stalthike ston foititi " << this->name << " " << this->surname << " me eputixia" << endl;
}


class Professor : public Person {
    private:
        string lesson;
    public:
        Professor();
        Professor(string s, string n, string em, string cd, string otherLess);
        Professor(const Professor &otherProf);
        ~Professor();
        void emfanise() override;
        void sendemail();
};

Professor::Professor() {
    lesson = "";
}

Professor::Professor(string s, string n, string em, string cd, string otherLess) : Person(n, s, em, cd){
    lesson = otherLess;
    cout << "O kathigitis ftiaxthke\n";
}

Professor::Professor(const Professor &otherProf) : Person(otherProf) {
    lesson = otherProf.lesson;
}

Professor::~Professor() {
    cout << "O kathigitis katastrafike...\n";
}

void Professor::emfanise() {
    cout << "O kathigitis me onoma " << this->name << " " << this->surname << " exei kwdiko " << this->code << " kai didaskei to mathima " << this->lesson << endl;
}

void Professor::sendemail() {
    cout << "To email stalthike ston kathigiti " << this->name << " " << this->surname << " me epituxia" << endl;
}


int main() {
    Person* people[4];
    people[0] = new Foititis("Giorgos", "Peos", "gpeos@gaymail.com", "6767", 3);
    people[1] = new Professor("Iwannna", "Puh", "iwannpuhhy@gmail.com", "6969", "Sexologia");
    people[2] = new Foititis("Xristina", "Kariopoulou", "xristkarr@gmail.com", "1234", 5);
    people[3] = new Professor("Panagiotis", "Folkopoulos", "pngfolk@gmail.com", "4444", "Folkologia");
    for(int i = 0; i < 4; i++) {
        people[i]->emfanise();
        people[i]->sendemail();
    }
    for(int i = 0; i < 4; i++) {
        delete people[i];
    }
    return 0;
}
#include "Person.h"
#include <cstring>
#include <string>

Person::Person(const char *inputAM, string inputName, char inputGdr)
{
    AM = new char[strlen(inputAM) + 1];
    strcpy(AM, inputAM);
    name = inputName;
    gender = inputGdr;
}

Person::Person(const Person &other)
{

    AM = new char[strlen(other.AM) + 1];
    strcpy(AM, other.AM);
    name = other.name;
    gender = other.gender;
}

Person::~Person()
{
    delete[] AM;
}

string Person::getName() const
{
    return name;
}

char Person::getGdr() const
{
    return gender;
}

const char *Person::getAM() const
{
    return AM;
}

void Person::setName(string newName)
{
    name = newName;
}

void Person::setGdr(char newGdr)
{
    gender = newGdr;
}

void Person::setAM(const char *newAM)
{
    delete[] AM;
    AM = new char[strlen(newAM) + 1];
    strcpy(AM, newAM);
}

ostream &operator<<(ostream &out, const Person &p) //το ίδιο έκανα εδώ με τον operator<< για ευκολία προαιρετικά
{
    out << p.getAM() << " " << p.getName() << " " << " (" << p.getName().length() << ")  " << " " << endl; // χρησιμοποιούμε .length() σε αντίθεση με strlen που χρησιμοποιούμε στη C αφού μιλάμε επίσης για string όπως δείξαμε και πάνω και όχι char*
        if(p.getGdr() == 'A') { //εδώ χρησίμευσε να βάλω αγγλικό Α και να γράψω άντρας λόγω συνεχών errors
            out << "Άντρας";
        }
        else if(p.getGdr() == 'G'){ //το ίδιο και εδώ
            out << "Γυναίκα";
        }
    return out;
}

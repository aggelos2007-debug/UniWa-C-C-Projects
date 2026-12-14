#pragma once
#include <iostream>
#include <cstring>
#include <string>

using namespace std;

class Person {
    protected:
        string name;
        char* AM;
        char gender;
    public:
        Person(const char* inputAM, string inputName, char inputGdr);
        Person(const Person& other);
        virtual ~Person();
        string getName() const;
        char getGdr() const;
        const char* getAM() const;
        void setName(string newName);
        void setGdr(char newGdr);
        void setAM(const char* newAM);
        virtual void sendemail() const = 0; // αυτό το κάνουμε για να υποχρεώσουμε τις υποκλάσεις να γράψουν τι θέλουν να κάνει ο κώδικάς του email ανάλογα με το αν είναι φοιτητής ή καθηγητής

};

ostream &operator<<(ostream &out, const Person &p);

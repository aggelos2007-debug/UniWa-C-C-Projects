#pragma once
#include <iostream>
#include <string>
#include "Professor.h" //το χρειαζόμαστε για να βλέπει την κλάση του καθηγητή

using namespace std;

class Lesson {
    private:
        char* code;
        string description;
        unsigned int semester;
        Professor* responProf; //εδώ βάζουμε δείκτη για να δείξουμε ποιος καθηγητής διδάσκει το μάθημα
    public:
        Lesson(char* inputCode, string inputDesc, unsigned int inputSem, Professor* inputProf);
        Lesson(const Lesson &other);
        ~Lesson();
        char* getCode() const;
        string getDesc() const;
        unsigned int getSem() const;
        Professor* getProf() const;
        void setCode(char* newCode);
        void setDesc(string newDesc);
        void setSem(unsigned int newSem);
        void setProf(Professor* newProf);
};

ostream &operator<<(ostream &out, Lesson &l);
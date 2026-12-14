#include "Lesson.h"
#include <iostream>

using namespace std;

Lesson::Lesson(char* inputCode, string inputDesc, unsigned int inputSem, Professor* inputProf){
    code = inputCode;
    description = inputDesc;
    semester = inputSem;
    responProf = inputProf; //χρησιμοποιείται ως μεταβλητή υπεύθυνου καθηγητή
}

Lesson::Lesson(const Lesson &other) {
    code = other.code;
    description = other.description;
    semester = other.semester;
    responProf = other.responProf;
}

Lesson::~Lesson() { //άδειος destructor γιατί την διαγραφή των μαθημάτων την αναλαμβάνουν όπως είδαμε στο services.cpp οι vectors ολοκληρωτικά
    ;
}

char* Lesson::getCode() const{ /*getters*/
    return code;
}

string Lesson::getDesc() const {
    return description;
}

unsigned int Lesson::getSem() const {
    return semester;
}

Professor* Lesson::getProf() const {
    return responProf;
}

void Lesson::setCode(char* newCode) { /*setters*/
    code = newCode;
}

void Lesson::setDesc(string newDesc) {
    description = newDesc;
}

void Lesson::setSem(unsigned int newSem) {
    semester= newSem;
}

void Lesson::setProf(Professor* newProf) {
    responProf = newProf;
}

ostream &operator<<(ostream &out, const Lesson &l){ /*αυτό με τον operator<< το βάζω σε περίπτωση που χρησιμεύσει γιατί μου φάνηκε καλή ιδέα*/
    out << "Κωδικός Μαθήματος: " << l.getCode() << "\n" << "Περιγραφή: "
    << l.getDesc() << "\n" << "Εξάμηνο Διδασκαλίας: " << l.getSem() << "\n"
    << " ";
    if (l.getProf() != nullptr) {
        out << "--Υπεύθυνος Μαθήματος: " << l.getProf()->getName();
    }
    else {
        out << "--Ο Υπεύθυνος δεν είναι ακόμα διαθέσιμος\n";
    }
    return out;
}
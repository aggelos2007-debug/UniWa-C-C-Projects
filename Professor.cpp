#include "Professor.h"
#include "Lesson.h"
#include <string>
#include <iostream>

using namespace std;

Professor::Professor(const char *inputAM, string inputName, char inputGdr, string inputSpec):Person(inputAM, inputName, inputGdr)
{
    speciality = inputSpec;
} // αυτός ο constructor δίνει να δώσει τα πάντα ο γονιός κλάση και δίνει μόνο την ειδικότητα

Professor::Professor(const Professor &other):Person(other)
{
    speciality = other.speciality;
} // αντιγράφει τα πάντα ο γονιός και μόνο την ειδικότητα αντιγράφει αυτή η κλάση

Professor::~Professor() {
    ;
}

void Professor::sendemail() const {
    cout << "-----Στάλθηκε email στον/στην καθηγητή/τρια: " << name << "-----" << endl;
}

string Professor::getSpec() const {
    return speciality;
}

void Professor::setSpec(string newSpec) {
    speciality = newSpec;
}

ostream &operator<<(ostream &out, const Professor &p) {
     out << p.getAM() << " " << p.getName() << " " << " (" << p.getName().length() << ")  " << " " << endl; // χρησιμοποιούμε .length() σε αντίθεση με strlen που χρησιμοποιούμε στη C αφού μιλάμε επίσης για string όπως δείξαμε και πάνω και όχι char*
        if(p.getGdr() == 'A') {
            out << "Άντρας";
        }
        else if(p.getGdr() == 'G'){
            out << "Γυναίκα";
        }
    out << " " << p.getSpec() << endl;
    return out;
}

void Professor::addLesson(Lesson* newLesson) {
    myLessons.push_back(newLesson);
}

void Professor::printLessons() const {
    cout << " Ο καθηγητής: " << name << "διδάσκει το μάθημα: " <<endl;

    if(myLessons.empty()) {
        cout << "Δεν διδάσκει κανένα μάθημα..." << endl;
        return;
    }

    for(size_t i = 0; i<myLessons.size(); i++) {
        cout << " - " << myLessons[i]->getCode() << " " << myLessons[i]->getDesc() << endl;
    }
}

vector<Lesson*> Professor::getLessons() const {
    return myLessons;
}
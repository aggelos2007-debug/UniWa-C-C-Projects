#include "Student.h"
#include "Lesson.h"
#include <cstring>
#include <iostream>
#include <clocale>
using namespace std;

Student::Student(const char *inputAM, string inputName):Person(inputAM, inputName, ' ') // δίνουμε αρχικές τιμές που ζητάει η εκφώνηση αλλά βάζω μόνο το εξάμηνο γιατί τα άλλα τα αναλαμβάνει ο γονιός δηλαδή το Person
{
    semester = 1;
}

Student::Student(const char *inputAM, string inputName, char inputGdr, unsigned int inputSem):Person(inputAM, inputName, inputGdr) // εισαγωγή από χρήστη νέων πληροφοριών για νέο φοιτητή
{
    semester = inputSem;
}

Student::Student(const Student &other):Person(other) // αντιγραφεί πληροφοριών ήδη υπάρχοντα φοιτητή σε νέο φοιτητή
{
    semester = other.semester;
}

Student::~Student() {
    ;
}

unsigned int Student::getSem() const
{
    return semester;
}

void Student::setSem(unsigned int newSem)
{
    semester = newSem;
}

ostream &operator<<(ostream &out, const Student &s)
{
    out << s.getAM() << " " << s.getName() << " " << " (" << s.getName().length() << ")  " << " " << endl; // χρησιμοποιούμε .length() σε αντίθεση με strlen που χρησιμοποιούμε στη C αφού μιλάμε επίσης για string όπως δείξαμε και πάνω και όχι char*
        if(s.getGdr() == 'A') {
            out << "Άντρας";
        }
        else if(s.getGdr() == 'G'){
            out << "Γυναίκα";
        }
    out << " " << s.getSem() << endl;
    return out;
}

void Student::operator-()
{
    if (gender == 'M')
    {
        gender = 'F';
    }
    else if (gender == 'F')
    {
        gender = 'M';
    }
    else if (gender == 'A') //εδώ βάζω αγγλικό Α για τον άντρα γιατί μου πέταγε συνεχώς errors με το και τα έβγαζε κινέζικα
    {
        gender = 'G';
    }
    else if (gender == 'G') // το ίδιο και για την γυναίκα
    {
        gender = 'A';
    }
}

Student &Student::operator++()
{
    semester++;
    return *this;
}

Student Student::operator++(int) // το int υπάρχει εκεί απλά για να αναγνωρίζει ο compiler ότι υπάρχουν δύο operators++ ένα για μετάυξηση και ένα για προαύξηση
{
    Student temp = *this;
    semester++;
    return temp;
}

Student &Student::operator-=(unsigned int lessSem)
{
    if (semester > lessSem)
    {
        semester -= lessSem;
    }
    else
    {
        semester = 1; // Δεν μπορεί να είναι μικρότερο από 1 αφού είναι unsigned int και αριθμός εξαμήνου
    }
    return *this;
}

Student &Student::operator+=(unsigned int extraSem)
{
    semester += extraSem;
    return *this;
}

void Student::sendemail() const {
    cout << "-----Στάλθηκε email στον/στην φοιτητή/τρια: " << name << "-----" << endl;
}

void Student::addLesson(Lesson* newLesson) {
    myLessons.push_back(newLesson);
}

void Student::printLessons() const {
    cout << "Ο μαθητής " << name << "παρακολουθεί το μάθημα: " << endl;

    if(myLessons.empty()) {
        cout << "Δεν παρακολουθεί ακόμα κάποιο μάθημα... \n" << endl;
        return;
    }
    for(size_t i=0; i<myLessons.size(); i++) {
        cout << " - "<< myLessons[i]->getCode() << " - " << myLessons[i]->getDesc() << endl;
    }
}

vector<Lesson*> Student::getLessons() const {
    return myLessons;
}
#include "Services.h"
#include "Student.h"
#include "Professor.h"
#include <iostream>
#include <string>
#include <stdexcept>
#include <fstream>
#include <sstream>
#include <vector>

using namespace std;

Services::Services() { /*εδώ δεν βάζουμε τίποτα στον κατασκευαστή γιατί του ζητάμε να μην κάνει τίποτα απλά να φτιάξει κενούς vectors που θα προσθέσουμε εμείς στη συνέχεια τα περιεχόμενα */
    ;
}

Services::~Services() {
    for(size_t i = 0; i<members.size(); i++) { /*πρώτα διαγράφουμε τα περιεχόμενα των vectors και μετά τους ίδιους τους vectors */
        delete members[i];
    }
    members.clear();

    for(size_t i = 0; i < lessons.size(); i++) { /*το ίδιο και εδώ*/
        delete lessons[i];
    }
    lessons.clear();

    cout << "Το φοιτητολόγιο δίεγραψε όλα του τα στοιχεία!\n" << endl;

}

void Services::addLesson(Lesson* l) {
    lessons.push_back(l); //εντολή εκχώρησης τιμής εντός vector
}

void Services::addMember(Person* p) {
    members.push_back(p);
}

void Services::printAllMembers() const {
    cout << "\n-----Μέλη Πανεπιστημίου-----\n" << endl;
    if(members.empty()) {
        cout << "Ο κατάλογος μαθητών είναι άδειος.\n" << endl;
        return;
    }
    for(size_t i=0; i < members.size(); i++) {
        cout << *(members[i]) << endl;
    }
}

void Services::printAllLessons() const {
    cout << "\n-----Μαθήματα Πανεπιστημίου-----\n" << endl;
    if(lessons.empty()) {
        cout << "Ο κατάλογος μελών είναι άδειος.\n" << endl;
        return;
    }
    for(size_t i = 0; i<lessons.size(); i++) {
        cout << " - " << lessons[i]->getCode() << " - " << lessons[i]->getDesc() << "Εξάμηνο: " << lessons[i]->getSem() << " " << endl;
    }
}

Person* Services::searchMember(string findAM) const {
    for(size_t i =0; i<members.size(); i++) {
        if(members[i]->getAM() == findAM) {
            return members[i];
        }
    }
    throw runtime_error("Σφάλμα εύρεσης μέλους με ΑΜ: " + findAM); //χρήση εντολής από βιβλιοθήκη stdexcept για εντοπισμό σφάλματος αν δεν υπάρχει το μέλος
}

Lesson* Services::searchLesson(string findCode) const {
    for(size_t i =0; i<lessons.size(); i++) {
        if(lessons[i]->getCode() == findCode) {
            return lessons[i];
        }
    }
    throw runtime_error("Σφάλμα εύρεσης μαθήματος με κωδικό: " + findCode); //χρήση εντολής από βιβλιοθήκη stdexcept για εντοπισμό σφάλματος αν δεν υπάρχει το μάθημα
}

void Services::emailStudent() const {
    cout << "\n-----Αποστολή μέιλ σε φοιτητή/τρια-----\n" << endl;
    int count = 0;
    for(size_t i =0; i<members.size(); i++) {
        if(Student* myStud = dynamic_cast<Student*>(members[i])){ //δυναμικό cast για μετατροπή από άτομο σε φοιτητή (Person* σε Student*)
            cout << "Αποστολή μέιλ στον/στην: " << myStud->getName() << endl;
            count++;
        }
    }
    cout << "Στάλθηκαν συνολικά: " << count << "μέιλ σε φοιτητές του πανεπιστημίου...\n" << endl;
}

void Services::emailProfessor() const {
    cout << "\n-----Αποστολή μέιλ σε καθηγητή/τρια-----\n" << endl;
    int count = 0;
    for(size_t i=0; i<members.size(); i++) {
        if(Professor* myProf = dynamic_cast<Professor*>(members[i])) { // το ίδιο και εδώ απλά για καθηγητή
            cout << "Αποστολή μέιλ στον/στην: " << myProf->getName() << endl;
            count++;
        }
    }
    cout << "Στάλθηκαν συνολικά: " << count << "μέιλ σε καθηγητές του πανεπιστημίου...\n" << endl;
}


void Services::saveStudentsCSV() const {
    ofstream file("students.csv"); //άνοιγμα αρχείου μέσω ofstream για αποθήκευση σε csv αρχείο
    if(!file.is_open()) {
        throw runtime_error("Σφάλμα ανοίγματος αρχείου αποθήκευσης φοιτητών..."); //χρήση εντολής από βιβλιοθήκη stdexcept για εντοπισμό σφάλματος αν δεν υπάρχει το αρχείο csv
    }
    for(size_t i = 0; i<members.size(); i++) {
        if(Student* myStud = dynamic_cast<Student*>(members[i])) { // εδώ το κάνουμε δυναμικό cast από Person* σε Student* για πρόσβαση στα δεδομένα του φοιτητή
            file <<myStud->getAM() << "," << myStud->getName() << "," << myStud->getSem() << "," << "\n";
        }
    }
    file.close(); // απαραίτητο κλείσιμο αρχείου
    cout << "Το αρχείο αποθήκευσης φοιτητών αποθηκεύτηκε...\n" << endl;
}

void Services::saveProfessorsCSV() const {
    ofstream file("professors.csv");
    if(!file.is_open()) {
        throw runtime_error("Σφάλμα ανοίγματος αρχείου αποθήκευσης καθηγητών..."); //χρήση εντολής από βιβλιοθήκη stdexcept για εντοπισμό σφάλματος αν δεν υπάρχει το αρχείο csv
    }
    for(size_t i = 0; i<members.size(); i++) {
        if(Professor* myProf = dynamic_cast<Professor*>(members[i])) {
            file <<myProf->getAM() << "," << myProf->getName() << "," << myProf->getSpec() << "," << "\n";
        }
    }
    file.close();
    cout << "Το αρχείο αποθήκευσης καθηγητών αποθηκεύτηκε...\n" << endl;
}

void Services::saveLessonsCSV() const {
    ofstream file("lessons.csv");
    if(!file.is_open()) {
        throw runtime_error("Σφάλμα ανοίγματος αρχείου αποθήκευσης μαθημάτων..."); //χρήση εντολής από βιβλιοθήκη stdexcept για εντοπισμό σφάλματος αν δεν υπάρχει το αρχείο csv
    }
    for(size_t i = 0; i<lessons.size(); i++) {
        file << lessons[i]->getCode() << "," << lessons[i]->getDesc() << "," << lessons[i]->getSem() << "," << "\n";
    }
    file.close();
    cout << "Το αρχείο αποθήκευσης μαθημάτων αποθηκεύτηκε...\n" << endl;
}

void Services::saveStudLessonsCSV() const {
    ofstream file("studlessons.csv");
    if(!file.is_open()) {
        throw runtime_error("Σφάλμα ανοίγματος αρχείου αποθήκευσης μαθημάτων φοιτητών..."); //χρήση εντολής από βιβλιοθήκη stdexcept για εντοπισμό σφάλματος αν δεν υπάρχει το αρχείο csv
    }
    for(size_t i =0; i < members.size(); i++) {
        if(Student* myStudLess = dynamic_cast<Student*>(members[i])) {
            vector<Lesson*> studLessons = myStudLess->getLessons();
            for(size_t j = 0; j<studLessons.size(); j++) {
                file << myStudLess->getAM() << "," << studLessons[j]->getCode() << "\n";
            }
        }
    }
    file.close();
    cout << "Το αρχείο αποθήκευσης μαθημάτων φοιτητών αποθηκεύτηκε...\n" << endl;
}

void Services::saveProfLessonsCSV() const {
    ofstream file("proflessons.csv");
    if(!file.is_open()) {
        cout << "Σφάλμα: Δεν ήταν δυνατό το άνοιγμα του αρχείου proflessons.csv" << endl;
        return;
    }
    for(size_t i = 0; i<lessons.size(); i++) {
        if(lessons[i] !=nullptr) {
            Professor* p = lessons[i]->getProf();
            if(p != nullptr) {
                file << p->getAM() << "," << lessons[i]->getCode() <<"\n";
            }
        }
    } 
    file.close();
    cout << "Το αρχείο αποθήκευσης μαθημάτων καθηγητών αποθηκεύτηκε...\n" << endl;
}

void Services::loadStudentsCSV() {
    ifstream file("students.csv"); //χρησιμοποιούμε το ifstream για να γράψουμε μέσα στο αρχείο
    if(!file.is_open()) {
        throw runtime_error("Σφάλμα ανοίγματος αρχείου φόρτωσης φοιτητών..."); //χρήση εντολής από βιβλιοθήκη stdexcept για εντοπισμό σφάλματος αν δεν υπάρχει το αρχείο csv
        cout << "Το αρχείο φόρτωσης φοιτητών δεν βρέθηκε...\n" << endl;
        return;
    }
    string line;
    while(getline(file, line)) { /*εδώ ουσιαστικά λέμε με την getline() να προσθέτει δεδομένα στο αρχείο μας από το line*/
        if(line.empty()) {
            continue;
        }
        stringstream ss(line); //το stringstream βοηθάει στην σωστή διαχείριση των strings μας από το line 
        string am, name, sex, semStud;
        getline(ss, am, ',');
        getline(ss, name, ',');
        getline(ss, sex, ',');
        getline(ss, semStud, ',');
        if(am == "") continue; //αυτό απλά απορρίπτει την περίπτωση που διαβάσει το enter και προχωράει στη συνέχεια
        int studSem = 1;
        try {
            studSem = stoi(semStud); // το κάνει αριθμό από string 
        } catch (const invalid_argument& e) { //εδώ ουσιαστικά το invaldi argument είναι το error που μπορεί να πετάξει λόγω της εντολής stoi από πάνω
            continue; // αγνοεί τη γραμμή με το error που προηγήθηκε από πάνω 
        }
        
        Student* newStud = new Student(am.c_str(), name, sex[0], studSem); /*εδώ το .c_str() το βάλαμε γιατί το αφμ το έχουμε δηλώσει πάνω ως string αλλά κανονικά είναι char* */
        addMember(newStud);
    }
    file.close();
    cout << "Το αρχείο φόρτωσης φοιτητών φορτώθηκε...\n" << endl;
}

void Services::loadProfessorsCSV() {
    ifstream file("professors.csv");
    if(!file.is_open()) {
        throw runtime_error("Σφάλμα ανοίγματος αρχείου φόρτωσης καθηγητών...");
        cout << "Το αρχείο φόρτωσης καθηγητών δεν βρέθηκε...\n" << endl;
        return;
    }
    string line;
    while(getline(file, line)) {
        if(line.empty()) {
            continue;
        }
        stringstream ss(line);
        string am, name, sex, speciality;
        getline(ss, am, ',');
        getline(ss, name, ',');
        getline(ss, sex, ',');
        getline(ss, speciality, ',');
        if(am == "") continue;
        Professor* newProf = new Professor(am.c_str(), name, sex[0], speciality);
        addMember(newProf);
    }
    file.close();
    cout << "Το αρχείο φόρτωσης καθηγητών φορτώθηκε...\n" << endl;
}

void Services::loadLessonsCSV() {
    ifstream file("lessons.csv");
    if(!file.is_open()) {
        throw runtime_error("Σφάλμα ανοίγματος αρχείου φόρτωσης μαθημάτων...");
        cout << "Το αρχείο φόρτωσης μαθημάτων δεν βρέθηκε...\n" << endl;
        return;
    }
    string line;
    while(getline(file, line)) {
        if(line.empty()) {
            continue;
        }
        stringstream ss(line);
        string code, desc, semLess;
        getline(ss, code, ',');
        getline(ss, desc, ',');
        getline(ss, semLess, ',');
        if(code == "") continue;
        int lessSem = 1;
        try {
            lessSem = stoi(semLess); 
        } catch (const invalid_argument& e) {
            continue; 
        }
        Lesson* newLesson = new Lesson((char*)code.c_str(), desc, lessSem, nullptr);
        addLesson(newLesson);
    }
    file.close();
    cout << "Το αρχείο φόρτωσης μαθημάτων φορτώθηκε...\n" << endl;
}

void Services::loadStudLessonsCSV() {
    ifstream file("studlessons.csv");
    if(!file.is_open()) {
        throw runtime_error("Σφάλμα ανοίγματος αρχείου φόρτωσης μαθημάτων φοιτητών...");
        cout << "Το αρχείο φόρτωσης μαθημάτων φοιτητών δεν βρέθηκε...\n" << endl;
    }
    string line;
    while(getline(file, line)) {
        if(line.empty()) {
            continue;
        }
        stringstream ss(line);
        string am, code;
        getline(ss, am, ',');
        getline(ss, code, ',');
        try { /* εδώ απλά ελέγχουμε για σφάλματα σχετικά με το αν ο μαθητής παρακολουθεί το μάθημα δηλαδή περιέχεται στον ίδιο τον μαθητή*/
            Person* p = searchMember(am);
            Lesson* l = searchLesson(code);
            Student* s = dynamic_cast<Student*>(p);
            if(s != nullptr) {
                s->addLesson(l);
            }
        }
        catch(const runtime_error& error) {
            cout << "Προέκυψε σφάλμα: " << error.what() << "\n" << endl; //το .what() είναι το μήνυμα του σφάλματος
        }
    }
    file.close();
    cout << "Το αρχείο φόρτωσης μαθημάτων φοιτητών φορτώθηκε...\n" << endl;
}

void Services::loadProfLessonsCSV() {
    ifstream file("proflessons.csv");
    if(!file.is_open()) {
        throw runtime_error("Σφάλμα ανοίγματος αρχείου φόρτωσης μαθημάτων καθηγητών...");
        cout << "Το αρχείο φόρτωσης μαθημάτων καθηγητών δεν βρέθηκε...\n" << endl;
    }
    string line;
    while(getline(file, line)) {
        if(line.empty()) {
            continue;
        }
        stringstream ss(line);
        string am, code;
        getline(ss, am, ',');
        getline(ss, code, ',');
        try { /*το ίδιο και για τον καθηγητή και για το μάθημα πυ διδάσκει*/
            Person* p = searchMember(am);
            Lesson* l = searchLesson(code);
            Professor* prof = dynamic_cast<Professor*>(p);
            if(prof != nullptr) { 
                prof->addLesson(l);
                l->setProf(prof); //εδώ προσθέτουμε τον καθηγητή ως υπεύθυνο
            }
        }
        catch(const runtime_error& error) {
            cout << "Προέκυψε σφάλμα: " << error.what() << "\n" << endl;
        }
    }
    file.close();
    cout << "Το αρχείο φόρτωσης μαθημάτων καθηγητών φορτώθηκε...\n" << endl;
}

void Services::editMember(string findAM) {
    Person* p = searchMember(findAM);
    if(p != nullptr) {
        cout << "Τορινό όνομα: " << p->getName() << endl;
        cout << "Εισάγετε νέο όνομα: ";
        string newName;
        cin.ignore(); // Καθαρίζει το Enter
        getline(cin, newName); // Διαβάζει τη γραμμή μαζί με τα κενά
        
        p->setName(newName);
    }
}

void Services::deleteMember(string findAM) {
    for(size_t i = 0; i<members.size(); i++) {
        if(members[i]->getAM() == findAM) {
            delete members[i];
            members.erase(members.begin() + i); //εδώ απλά πάμε από την αρχή των μελών μέχρι το i που έχουμε στη for για πλήρη διαγραφή
            cout << "Το μέλος με ΑΜ: " << findAM << " διαγράφηκε...\n" << endl;
            return;
        }
    }
}

void Services::editLesson(string findCode) {
    Lesson* l = searchLesson(findCode);
    if(l != nullptr) {
        cout << "Τορινή περιγραφή: " << l->getDesc() << endl;
        cout << "Εισάγετε νέα περιγραφή: ";
        string newDesc;
        cin.ignore(); //εδώ το .ignore() ουσιαστικά αγνοεί το enter
        getline(cin, newDesc);
        l->setDesc(newDesc);
    }
}

void Services::deleteLesson(string findCode) {
    for(size_t i = 0; i<lessons.size(); i++) {
        if(lessons[i]->getCode() == findCode) {
            delete lessons[i];
            lessons.erase(lessons.begin() + i);
            cout << "Το μάθημα με κωδικό: " << findCode << " διαγράφηκε...\n" << endl;
            return;
        }
    }
}
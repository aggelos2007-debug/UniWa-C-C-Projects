#include <iostream> /*ΠΡΟΣΟΧΗ!!! στο φίλο έχω βάλει αγγλικό Α και G λόγω συνεχών errors που μου πέταγε ο compiler οπότε για ευκολία αναφέρω και σε άλλα σχόλια μέσα στα αρχεία .cpp */
#include "Services.h"
#include "Student.h"
#include "Professor.h"
#include "Person.h"

using namespace std;

int main(int argc, char *argv[])
{
    Services myService; /*εδώ δημιούργησα μενού για να κάνω κάποιες δοκιμές ώστε να δω αν δουλεύει σωστά το πρόγραμμα*/
    cout << "-----Φοιτητολόγιο Πανεπιστημίου-----\n" << endl;
    myService.loadStudentsCSV(); // φόρτωση όλων των csv αρχείων μου
    myService.loadProfessorsCSV();
    myService.loadLessonsCSV();
    myService.loadStudLessonsCSV();
    myService.loadProfLessonsCSV();
    Student* s1 = new Student("25000000", "Νικόλας Νικολάου", 'A', 7);
    Professor* p1 = new Professor("111111", "Γεωργία Γεωργίου", 'G', "Φυσικός");
    Lesson* l1 = new Lesson((char*)"00000", "Κυκλώματα", 3, p1);
    Student* s2 = new Student("25111111", "Μαρία Παπαδοπούλου", 'G', 2);
    Professor* p2 = new Professor("222222", "Χρήστος Χρήστου", 'A', "Μαθηματικός");
    Lesson* l2 = new Lesson((char*)"11111", "Στατιστική", 1, p2);
    myService.addMember(s1);
    myService.addMember(p1);
    myService.addLesson(l1);
    myService.addMember(s2);
    myService.addMember(p2);
    myService.addLesson(l2);
    p1->addLesson(l1);
    p2->addLesson(l2);
    int choice;
    do {
        cout << "Επιλογές λειτουργίας φοιτητολογίου: \n" << endl;
        cout <<"1. Εμφάνιση όλων των μελών του Πανεπιστημίου\n" << endl;
        cout <<"2. Εμφάνιση όλων των μαθημάτων του Πανεπιστημίου\n" << endl;
        cout <<"3. Αποστολή email σε όλους τους φοιτητές\n" << endl;
        cout <<"4. Αποστολή email σε όλους τους καθηγητές\n" << endl;
        cout <<"5. Επεξεργασία μελών φοιτητολογίου\n" << endl;
        cout <<"6. Διαγραφή μελών φοιτητολογίου\n" << endl;
        cout <<"7. Επεξεργασία μαθημάτων φοιτητολογίου\n" << endl;
        cout <<"8. Διαγραφή μαθημάτων φοιτητολογίου\n" << endl;
        cout <<"9. Έξοδος\n" << endl;
        cout << "Επιλoγή λειτουργίας: ";
        cin >> choice;
        switch (choice) { //μενού επιλογών με έξοδο το 9
            case 1:
                cout << "\n-----Μέλη Πανεπιστημίου-----\n" << endl;
                myService.printAllMembers();
                break;
            case 2:
                cout << "\n-----Μαθήματα Πανεπιστημίου-----\n" << endl;
                myService.printAllLessons();
                break;
            case 3:
                myService.emailStudent();
                break;
            case 4:
                myService.emailProfessor();
                break;
            case 5: {
                string am;
                cout << "Εισάγετε ΑΜ μέλους προς επεξεργασία: ";
                cin >> am;
                myService.editMember(am);
                break;
            }
            case 6: {
                string am;
                cout << "Εισάγετε ΑΜ μέλους προς διαγραφή: ";
                cin >> am;
                myService.deleteMember(am);
                break;
            }
            case 7: {
                string code;
                cout << "Εισάγετε κωδικό μαθήματος προς επεξεργασία: ";
                cin >> code;
                myService.editLesson(code);
                break;
            }
            case 8: {
                string code;
                cout << "Εισάγετε κωδικό μαθήματος προς διαγραφή: ";
                cin >> code;
                myService.deleteLesson(code);
                break;
            }
            case 9:
                cout << "Έξοδος από το φοιτητολόγιο και αποθήκευση δεδομένων...\n" << endl;
                myService.saveStudentsCSV(); //τελική αποθήκευση των csv για σιγουριά
                myService.saveProfessorsCSV();
                myService.saveLessonsCSV();
                myService.saveStudLessonsCSV();
                myService.saveProfLessonsCSV();
                break;
            default:
                cout << "Λάθος επιλογή, επιλέξτε ξανά!\n" << endl;

        }
    } while(choice != 9);
    return 0;
}

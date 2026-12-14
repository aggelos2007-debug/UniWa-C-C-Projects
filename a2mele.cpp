#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

class Student
{
private:
    int am;
    char *name;
    int semester;
    bool isActive;

public:
    Student(int studentAm, const char *studentName, int sem, bool active)
    {
        am = studentAm;
        semester = sem;
        isActive = active;
        name = new char[strlen(studentName) + 1];
        strcpy(name, studentName);
    }

    ~Student()
    {
        delete[] name;
    }

    int getmAm() const
    {
        return am;
    }
    const char *getName() const
    {
        return name;
    }
    int getSemester() const
    {
        return semester;
    }
};

Student **readCSV(const string &filename, int &count)
{
    Student **studentList = new Student *[100];
    count = 0;
    ifstream file(filename);
    if (!file.is_open())
    {
        cout << "Σφάλμα στο άνοιγμα αρχείου!" << endl;
        return studentList;
    }
    string tempName, tempAm, tempSem, tempActive;
    while (getline(file, tempAm, ','))
    {
        getline(file, tempName, ',');
        getline(file, tempSem, ',');
        getline(file, tempActive);
        int am = stoi(tempAm);
        int sem = stoi(tempSem);
        bool active = (tempActive);
        studentList[count] = new Student(am, tempName.c_str(), sem, active);
        count++;
    }
    file.close();
    return studentList;
}

void printActiveStudents(Student **list, int count)
{
    cout << "Ενεργοί φοιτητές:" << endl;
    for (int i = 0; i < count; i++)
    {
        if (list[i]->getActive() == true)
        {
            cout << "AM: " << list[i]->getmAm() << ", Name: " << list[i]->getName() << ", Semester: " << list[i]->getSemester() << endl;
        }
    }
}

int main()
{
    setlocale(LC_ALL, "el_GR.UTF-8");
    int totalStudents = 0;
    Student **myStudents = readCSV("students.csv", totalStudents);
    printActiveStudents(myStudents, totalStudents);
    for (int i = 0; i < totalStudents; i++)
    {
        delete myStudents[i];
    }
    delete[] myStudents;
    return 0;
}
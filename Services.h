#pragma once
#include <vector>
#include <string>
#include "Person.h"
#include "Lesson.h"

using namespace std;

class Services {
    private:
        vector<Person*> members;
        vector<Lesson*> lessons;
    public:
        Services();
        ~Services();
        void addMember(Person* p);
        void addLesson(Lesson* l);
        void printAllMembers() const;
        void printAllLessons() const;
        Person* searchMember(string findAM) const;
        Lesson* searchLesson(string findCode) const;
        void emailStudent() const;
        void emailProfessor() const;
        void saveStudentsCSV() const;
        void saveProfessorsCSV() const;
        void saveLessonsCSV() const;
        void saveStudLessonsCSV() const;
        void saveProfLessonsCSV() const;
        void loadStudentsCSV();
        void loadProfessorsCSV();
        void loadLessonsCSV();
        void loadStudLessonsCSV();
        void loadProfLessonsCSV();
        void editMember(string findAM);
        void deleteMember(string findAM);
        void editLesson(string findCode);
        void deleteLesson(string findCode);
};
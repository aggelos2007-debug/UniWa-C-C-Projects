#pragma once
#include "Person.h"
#include <string>
#include <vector>

using namespace std;

class Lesson;

class Professor:public Person {
    protected:
        string speciality;
        vector<Lesson*> myLessons;
    public:
        Professor(const char *inputAM, string inputName, char inputGdr, string inputSpec);
        Professor(const Professor &other);
        ~Professor();
        void sendemail() const override;
        string getSpec() const;
        void setSpec(string newSpec);
        void printLessons() const;
        void addLesson(Lesson* newLesson);
        vector<Lesson*> getLessons() const;
};

ostream &operator<<(ostream &out, const Professor &s);
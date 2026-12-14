#pragma once
#include "Person.h"
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Lesson;

class Student:public Person {
    public:
        Student(const char *inputAM, string inputName);
        Student(const char *inputAM, string inputName, char inputGdr, unsigned int inputSem);
        Student(const Student &other);
        ~Student();
        void operator-();
        Student &operator++();    // προαύξηση (++student)
        Student operator++(int); // μεταύξηση (student++)
        Student &operator-=(unsigned int lessSem);
        Student &operator+=(unsigned int extraSem);
        void sendemail() const override;
        unsigned int getSem() const;
        void setSem(unsigned int newSem);
        void addLesson(Lesson* newLesson);
        void printLessons() const;
        vector<Lesson*> getLessons() const;
    protected:
        unsigned int semester;
        vector<Lesson*> myLessons;
};

ostream &operator<<(ostream &out, const Student &s);
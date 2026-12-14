
#include <iostream>
#include <string>
#include <cstring>
#include <clocale>
using namespace std;

class Student
{
private:
    char *AM;
    string name;
    char gender;
    unsigned int semester;

public:
    Student(const char *inputAM, string inputName);
    Student(const char *inputAM, string inputName, char inputGdr, unsigned int inputSem);
    Student(const Student &other);
    ~Student();
    string getName() const;
    char getGdr() const;
    unsigned int getSem() const;
    const char *getAM() const;
    void setName(string newName);
    void setGdr(char newGdr);
    void setSem(unsigned int newSem);
    void setAM(const char *newAM);
    void operator-();
    Student &operator++();   // προαύξηση (++student)
    Student operator++(int); // μεταύξηση (student++)
    Student &operator-=(unsigned int lessSem);
    Student &operator+=(unsigned int extraSem);
};

Student::Student(const char *inputAM, string inputName)
{

    AM = new char[strlen(inputAM) + 1];
    strcpy(AM, inputAM);
    name = inputName;
    semester = 1;
    gender = ' ';
}

Student::Student(const char *inputAM, string inputName, char inputGdr, unsigned int inputSem)
{

    AM = new char[strlen(inputAM) + 1];
    strcpy(AM, inputAM);
    name = inputName;
    gender = inputGdr;
    semester = inputSem;
}

Student::Student(const Student &other)
{

    AM = new char[strlen(other.AM) + 1];
    strcpy(AM, other.AM);
    name = other.name;
    gender = other.gender;
    semester = other.semester;
}

Student::~Student()
{
    delete[] AM;
}

string Student::getName() const
{
    return name;
}

char Student::getGdr() const
{
    return gender;
}

unsigned int Student::getSem() const
{
    return semester;
}

const char *Student::getAM() const
{
    return AM;
}

void Student::setName(string newName)
{
    name = newName;
}

void Student::setGdr(char newGdr)
{
    gender = newGdr;
}

void Student::setSem(unsigned int newSem)
{
    semester = newSem;
}

void Student::setAM(const char *newAM)
{
    delete[] AM;
    AM = new char[strlen(newAM) + 1];
    strcpy(AM, newAM);
}

ostream &operator<<(ostream &out, const Student &s)
{
    out << s.getAM() << " "
        << s.getName() << " (" << s.getName().length() << ")  "
        << s.getGdr() << " "
        << s.getSem() << endl;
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
}

Student &Student::operator++()
{
    semester++;
    return *this;
}

Student Student::operator++(int)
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

int main(int argc, char *argv[])
{

    Student *myClass = new Student[3]{
        Student("25111111", "John Snow", 'M', 1),
        Student("25999999", "Γιώργος Γεωργίου", 'M', 4),
        Student("25000000", "Mary Poppins", 'F', 8)};

    cout << "Αρχική Κατάσταση Φοιτητών" << endl;
    for (int i = 0; i < 3; i++)
    {
        cout << myClass[i] << endl;
    }

    cout << "Κατάσταση φοιτητών μετά από ανανέωση πληροφοριών" << endl;
    myClass[0] += 1;
    -myClass[1];
    myClass[2] -= 2;
    cout << myClass[0] << "\n"
         << myClass[1] << "\n"
         << myClass[2] << "\n"
         << endl;

    delete[] myClass;

    return 0;
}
#include <iostream>
#include <clocale>
#include <string>

using namespace std;

class TimeOfDay
{
private:
    int h, m, s;
    void normalize()
    {
        m += s / 60;
        s = s % 60;
        h += m / 60;
        m = m % 60;
        h = h % 24;
    }

public:
    TimeOfDay(int hours = 0, int minutes = 0, int seconds = 0)
    {
        h = hours;
        m = minutes;
        s = seconds;
        normalize();
    }
    TimeOfDay(const TimeOfDay &other)
    {
        h = other.h;
        m = other.m;
        s = other.s;
    }
    TimeOfDay operator+(const TimeOfDay &other)
    {
        return TimeOfDay(other.h + h, other.m + m, other.s + s);
    }
    TimeOfDay operator+(int ExtraSeconds)
    {
        return TimeOfDay(h, m, s + ExtraSeconds);
    }
    bool operator==(const TimeOfDay &other)
    {
        if (h == other.h && m == other.m && s == other.s)
        {
            return true;
        }
        return false;
    }
    string toString() const
    {
        return to_string(h) + ":" + to_string(m) + ":" + to_string(s);
    }
};

int main()
{
    setlocale(LC_ALL, "el_GR.UTF-8");
    TimeOfDay *t1 = new TimeOfDay(10, 30, 45);
    TimeOfDay *t2 = new TimeOfDay(10, 30, 45);
    TimeOfDay *t3 = new TimeOfDay(2, 15, 15);
    TimeOfDay *t4 = new TimeOfDay(1, 30, 30);
    cout << "Χρόνος t1: " << t1->toString() << endl;
    cout << "Χρόνος t2: " << t2->toString() << endl;
    cout << "Χρόνος t3: " << t3->toString() << endl;
    cout << "Χρόνος t4: " << t4->toString() << endl;
    if (*t1 == *t2)
    {
        cout << "t1 και t2 είναι ίσα." << endl;
    }
    else
    {
        cout << "t1 και t2 δεν είναι ίσα." << endl;
    }
    return 0;
}
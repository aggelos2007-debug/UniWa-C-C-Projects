#include <iostream>
#include <string>
#include <cstdlib>

using namespace std;


class Time {
    private:
        int hour;
        int min;
        int sec;
    public:
        Time();
        Time(int h, int m, int s);
        Time(const Time &t);
        ~Time();
        Time operator+(const int &number);
        Time operator+(const Time &num);
        string toString();
        bool operator==(const Time &numOra) const;
};

Time::Time() {
    hour = 0;
    min = 0;
    sec = 0;
}

Time::Time(int h, int m, int s) {
    hour = h;
    min = m;
    sec = s;
}

Time::Time(const Time &t) {
    hour = t.hour;
    min = t.min;
    sec = t.sec;
}

Time::~Time() {
    
}

Time Time::operator+(const int &number) {
    int th = (this->hour * 3600);
    int tm = (this->min * 60);
    int ts = this->sec;
    int sum  = th + tm + ts + number;
    int hours = sum / 3600;
    int upol = sum % 3600;
    int minutes = upol / 60;
    int seconds = upol % 60;
    return Time(hours, minutes, seconds);  
}

Time Time::operator+(const Time &num) {
    int tHour = (this->hour * 3600);
    int tMin = (this->min * 60);
    int tSec = this->sec;
    int nHour = (num.hour *3600);
    int nMin = (num.min * 60);
    int nSec = num.sec;
    int sumTn = tHour + tMin + tSec + nHour + nMin + nSec;
    int hourss = sumTn / 3600;
    int upoloipo = sumTn % 3600;
    int minutess = upoloipo / 60;
    int secondss =  upoloipo % 60;
    return Time(hourss, minutess, secondss);

}

string Time::toString() {
    string oraHmeras = to_string(this->hour) + ":" + to_string(this->min) + ":" + to_string(this->sec);
    return oraHmeras;
}

bool Time::operator==(const Time &numOra) {
    if ( (this->hour == numOra.hour) && (this->min == numOra.min) && (this->sec == numOra.sec) ) return true;
    else return false;
}

int main() {
    Time t1(11, 47, 23);
    Time t2(10, 34, 11);
    Time t3(t1);
    Time oraDeut = t1 + 46;
    cout << "H prosthesi me ta 46 deutera einai:" << oraDeut.toString() << "\n" << endl;
    Time t4 = t1 + t2;
    cout << "H prosthesi einai: " << t4.toString() << "\n" << endl; 
    cout << "H ora t2 se string einai: " << t2.toString() << "\n" << endl;
    if ( t1 == t3 ) {
        cout << "Ta t1 kai t3 einai isa!!!\n" << endl;
    }
    else {
        cout << "Ta t1 kai t3 den einai isa...\n" << endl;
    }
    return 0;
}
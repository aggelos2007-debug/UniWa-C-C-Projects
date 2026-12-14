#include <iostream>
#include <vector>
#include <string>


using namespace std;


class Mathitis {
    private:
        string onoma;
        vector<int> bathmoi;
    public:
        Mathitis();
        Mathitis(const string otherOn);
        ~Mathitis();
        void prosthesiBathmou(int grade);
        float mesosOros();
        string getOnoma() const;
};

Mathitis::Mathitis() {
    onoma = "";
}

Mathitis::Mathitis(const string otherOn) {
    onoma = otherOn;
}

Mathitis::~Mathitis()  {

}


void Mathitis::prosthesiBathmou(int grade) {
    bathmoi.push_back(grade);
}

float Mathitis::mesosOros() {
    float sum = 0.0;
    for(size_t i = 0; i < bathmoi.size(); i++) {
        sum = sum + bathmoi[i];
    }
    float mo = sum / ((float)bathmoi.size());
    return mo;
}

string Mathitis::getOnoma() const {
    return onoma;
}

string highMo(vector<Mathitis> &mathites) {
    string maxOn = "";
    float max = 0.0;
    for(size_t i = 0; i < mathites.size(); i++) {
        if(mathites[i].mesosOros() > max){
            maxOn = mathites[i].getOnoma();
        }
    }
    return maxOn;
}

int main() {
    Mathitis a("Maria");
    Mathitis b("Aggelos");
    Mathitis c("Iwanna");
    a.prosthesiBathmou(8);
    a.prosthesiBathmou(9);
    a.prosthesiBathmou(4);
    b.prosthesiBathmou(8);
    b.prosthesiBathmou(5);
    b.prosthesiBathmou(6);
    c.prosthesiBathmou(9);
    c.prosthesiBathmou(3);
    c.prosthesiBathmou(6);
    cout << "H mathitiria "<< a.getOnoma() << " exei meso oro sta mathimata: "<< a.mesosOros() << endl; 
    cout << "O mathitis "<< b.getOnoma() << " exei meso oro sta mathimata: "<< b.mesosOros() << endl;
    cout << "H mathitria "<< c.getOnoma() << " exei meso oro sta mathimata: "<< c.mesosOros() << endl;
    vector<Mathitis> stud;
    stud.push_back(a);
    stud.push_back(b);
    stud.push_back(c);
    cout << "O mathitis me ton megalutero meso oro einai o/h " << highMo(stud) << endl;
    return 0;
}
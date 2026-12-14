#include <iostream>
#include <vector>
#include <cstdlib>
#include <cstring>

using namespace std;

class Car {
    private:
        char *brand;
        int hp;
    public:
        Car();
        Car(const char *otherB, int otherHp);
        Car(const Car &otherCar);
        ~Car();
        Car& operator=(const Car &otherC);
        const char* getBrand() const;
        int getHp() const;
};

Car::Car() {
    brand = new char[1];
    strcpy(brand, "");
    hp = 0;
}

Car::Car(const char *otherB, int otherHp) {
    brand = new char[strlen(otherB) + 1];
    strcpy(brand, otherB);
    hp = otherHp;
}

Car::Car(const Car &otherCar) {
    brand = new char[strlen(otherCar.brand) + 1];
    strcpy(brand, otherCar.brand);
    hp = otherCar.hp;
}

Car::~Car() {
    delete[] brand;
}

Car& Car::operator=(const Car &otherC) {
    if(this == &otherC) return *this;
    delete[] brand;
    brand = new char[strlen(otherC.brand) + 1];
    strcpy(brand, otherC.brand);
    hp = otherC.hp;
    return *this;
}

const char* Car::getBrand() const {
    return brand;
}

int Car::getHp() const {
    return hp;
}

int biggerHp(vector<Car> &automob, int horsePower) {
    int sum = 0;
    for(size_t i = 0; i < automob.size(); i++) {
        if(horsePower < automob[i].getHp()) {
            sum = sum + 1;
        }
    }
    return sum;
}


int main() {
    Car mazda("Mazda", 400);
    Car toyota("Toyota", 250);
    Car mazda2(mazda);
    vector<Car> carVect;
    carVect.push_back(mazda);
    carVect.push_back(toyota);
    carVect.push_back(mazda2);
    cout << "The number of cars that have more than 300 Horse Power are: " << biggerHp(carVect, 300) << endl;
    return 0;
}


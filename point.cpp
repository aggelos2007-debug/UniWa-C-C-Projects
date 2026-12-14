#include <iostream>
#include <vector>

using namespace std;

class Circle {
    private:
        double r;
    public:
        Circle();
        ~Circle();
        Circle(double other);
        double emvadon();
};

Circle::Circle() {
    r = 0.0;
}

Circle::~Circle() {
    ;
}

Circle::Circle(double other) {
    r = other;
}

double Circle::emvadon() {
    double pi = 3.14159;
    double emb = pi * r * r;
    return emb;
}

double embAll(vector<Circle> &circles) {
    double sum = 0.0;
    for(size_t i = 0; i < circles.size(); i++) {
        sum = sum + circles[i].emvadon();
    }
    return sum;
}

int main() {
    Circle a(5.8);
    Circle b(7.6);
    Circle c(9.9);
    Circle d(8.8);
    cout << "The areas of circle a, b, c, d are: " << a.emvadon() << ", " << b.emvadon() << ", " << c.emvadon() << ", " << d.emvadon() << endl;
    vector<Circle> circ;
    circ.push_back(a);
    circ.push_back(b);
    circ.push_back(c);
    circ.push_back(d);
    cout << "The overall are of the circles is: " << embAll(circ) << endl;
    return 0;
}
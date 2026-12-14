#include <iostream>
#include <cmath>

using namespace std;

class Point {
    private:
        double x;
        double y;
    public:
        Point();
        Point(double otherX, double otherY);
        ~Point();
        double pointDist();
        void printDist();
};

Point::Point() {
    x = 0.0;
    y = 0.0;
}

Point::Point(double otherX, double otherY) {
    x = otherX;
    y = otherY;
}

Point::~Point() {
    ;
}

double Point::pointDist() {
    double distance;
    distance = sqrt((x * x) + (y * y));
    return distance;
}

void Point::printDist() {
    cout << "The distance of the point from the start point O(0,0) is: " << this->pointDist() << endl;
}

int main() {

    Point a(3.5, 6.7);
    a.pointDist();
    a.printDist();
    return 0;
}


#include "Fixed.hpp"
#include "Point.hpp"

bool bsp( Point const a, Point const b, Point const c, Point const point);

int main() {

    Point a(0, 0);
    Point b(5, 0);
    Point c(0, 5);

    Point point1(1, 1);
    Point point2(6, 6);

    std::cout << "Point1 is " << (bsp(a, b, c, point1) ? "inside" : "outside") << " the triangle." << std::endl;
    std::cout << "Point2 is " << (bsp(a, b, c, point2) ? "inside" : "outside") << " the triangle." << std::endl;

    return 0;
}
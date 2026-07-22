#include <iostream>
#include <cmath>
#ifndef POINT_HPP
# define POINT_HPP

class Point {
private:
    float _x;
    float _y;

public:
    Point();
    Point(float x, float y);
    Point(const Point& other);
    Point& operator=(const Point& other);
    ~Point();

    float getX() const;
    float getY() const;
};
#endif
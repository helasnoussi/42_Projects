#include "Fixed.hpp"
#include "Point.hpp"
#include <cmath>

bool bsp(Point const a, Point const b, Point const c, Point const point) {
	float area_abc = std::abs((a.getX() * (b.getY() - c.getY()) + b.getX() * (c.getY() - a.getY()) + c.getX() * (a.getY() - b.getY())) / 2.0);
	float area_abp = std::abs((a.getX() * (b.getY() - point.getY()) + b.getX() * (point.getY() - a.getY()) + point.getX() * (a.getY() - b.getY())) / 2.0);
	float area_acp = std::abs((a.getX() * (c.getY() - point.getY()) + c.getX() * (point.getY() - a.getY()) + point.getX() * (a.getY() - c.getY())) / 2.0);
	float area_bcp = std::abs((b.getX() * (c.getY() - point.getY()) + c.getX() * (point.getY() - b.getY()) + point.getX() * (b.getY() - c.getY())) / 2.0);

	return area_abc == area_abp + area_acp + area_bcp;
}
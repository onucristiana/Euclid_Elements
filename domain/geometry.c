
#include "geometry.h"
#include <math.h>

//Computes the distance between two points.
double point_distance(Point a, Point b) {
    double dx = b.x - a.x;
    double dy = b.y - a.y;

    return hypot(dx, dy);
}

int point_is_valid(Point p) {
    return isfinite(p.x) && isfinite(p.y);
}

int circle_is_valid(Circle c) {
    return point_is_valid(c.center) &&
           isfinite(c.radius) &&
           c.radius > 0.0;
}

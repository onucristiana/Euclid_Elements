
#ifndef GEOMETRY_H
#define GEOMETRY_H

typedef struct {
    double x;
    double y;
} Point;

//Calculates the Euclidean distance between two points.
//param a: First point.
//param b: Second point.
//return: Distance between a and b.
double point_distance(Point a, Point b);


//Checks whether a point has finite coordinates.
//param p: Point to validate.
//return 1: if valid, 0 otherwise.
int point_is_valid(Point p);



typedef struct {
    Point center;
    double radius;
} Circle;

//Checks whether a circle is valid.
//param c: Circle to validate.
//return 1: if valid, 0 otherwise.
int circle_is_valid(Circle c);


typedef enum {
    CIRCLE_INTERSECTION_INVALID = -1,
    CIRCLE_INTERSECTION_NONE = 0,
    CIRCLE_INTERSECTION_TANGENT = 1,
    CIRCLE_INTERSECTION_TWO = 2,
    CIRCLE_INTERSECTION_COINCIDENT = 3
} CircleIntersectionType;



typedef struct {
    CircleIntersectionType type;
    Point p1;
    Point p2;
} CircleIntersection;

//Computes the intersection of two circles.
//param c1 First circle.
//param c2 Second circle.
//return Intersection type and points, if they exist.
CircleIntersection circle_intersection(Circle c1, Circle c2);


#endif

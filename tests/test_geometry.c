
#include <assert.h>
#include <math.h>
#include <stdio.h>

#include "../domain/geometry.h"

void test_point_distance(void) {
    Point a = {2.0, 3.0};
    Point b = {5.0, 7.0};

    double result = point_distance(a, b);

    assert(fabs(result - 5.0) < 1e-9);
}

void test_same_point(void) {
    Point a = {3.0, 4.0};

    assert(point_distance(a, a) == 0.0);
}

void test_negative_coordinates(void) {
    Point a = {-2.0, -3.0};
    Point b = {1.0, 1.0};

    assert(fabs(point_distance(a, b) - 5.0) < 1e-9);
}


void test_point_validation(void) {
    Point valid = {2.0, 3.0};
    Point invalid_x = {NAN, 3.0};
    Point invalid_y = {2.0, INFINITY};

    assert(point_is_valid(valid) == 1);
    assert(point_is_valid(invalid_x) == 0);
    assert(point_is_valid(invalid_y) == 0);
}

void test_circle_validation(void) {
    Circle valid = {{0.0, 0.0}, 5.0};
    Circle zero_radius = {{0.0, 0.0}, 0.0};
    Circle negative_radius = {{0.0, 0.0}, -2.0};
    Circle invalid_center = {{NAN, 0.0}, 5.0};
    Circle infinite_radius = {{0.0, 0.0}, INFINITY};

    assert(circle_is_valid(valid) == 1);
    assert(circle_is_valid(zero_radius) == 0);
    assert(circle_is_valid(negative_radius) == 0);
    assert(circle_is_valid(invalid_center) == 0);
    assert(circle_is_valid(infinite_radius) == 0);
}

void test_circle_intersection_two(void) {
    Circle c1 = {{0.0, 0.0}, 5.0};
    Circle c2 = {{6.0, 0.0}, 5.0};

    CircleIntersection result = circle_intersection(c1, c2);

    assert(result.type == CIRCLE_INTERSECTION_TWO);

    assert(fabs(result.p1.x - 3.0) < 1e-9);
    assert(fabs(result.p2.x - 3.0) < 1e-9);

    assert(fabs(fabs(result.p1.y) - 4.0) < 1e-9);
    assert(fabs(fabs(result.p2.y) - 4.0) < 1e-9);
    assert(fabs(result.p1.y + result.p2.y) < 1e-9);
}

void test_circle_intersection_tangent(void) {
    Circle c1 = {{0.0, 0.0}, 5.0};
    Circle c2 = {{10.0, 0.0}, 5.0};

    CircleIntersection result = circle_intersection(c1, c2);

    assert(result.type == CIRCLE_INTERSECTION_TANGENT);
    assert(fabs(result.p1.x - 5.0) < 1e-9);
    assert(fabs(result.p1.y) < 1e-9);
}

void test_circle_intersection_none(void) {
    Circle c1 = {{0.0, 0.0}, 2.0};
    Circle c2 = {{10.0, 0.0}, 2.0};

    CircleIntersection result = circle_intersection(c1, c2);

    assert(result.type == CIRCLE_INTERSECTION_NONE);
}

void test_circle_intersection_coincident(void) {
    Circle c1 = {{1.0, 2.0}, 5.0};
    Circle c2 = {{1.0, 2.0}, 5.0};

    CircleIntersection result = circle_intersection(c1, c2);

    assert(result.type == CIRCLE_INTERSECTION_COINCIDENT);
}

void test_circle_intersection_invalid(void) {
    Circle c1 = {{NAN, 0.0}, 5.0};
    Circle c2 = {{0.0, 0.0}, 5.0};

    CircleIntersection result = circle_intersection(c1, c2);

    assert(result.type == CIRCLE_INTERSECTION_INVALID);
}

void test_circle_intersection_contained(void) {
    Circle c1 = {{0.0, 0.0}, 10.0};
    Circle c2 = {{1.0, 0.0}, 2.0};

    CircleIntersection result = circle_intersection(c1, c2);

    assert(result.type == CIRCLE_INTERSECTION_NONE);
}



int main(void) {
    test_point_distance();
    test_same_point();
    test_negative_coordinates();
    test_point_validation();
    test_circle_validation();
    test_circle_intersection_two();
    test_circle_intersection_tangent();
    test_circle_intersection_none();
    test_circle_intersection_coincident();
    test_circle_intersection_invalid();
    test_circle_intersection_contained();

    printf("All geometry tests passed!\n");

    return 0;
}


#include "proof_engine.h"
#include <stddef.h>

#include <math.h>

int construct_equilateral_triangle(
    Point A,
    Point B,
    EquilateralTriangle *result
) {
    if (result == NULL) {
        return 0;
    }

    if (!point_is_valid(A) || !point_is_valid(B)) {
        return 0;
    }

    double distance = point_distance(A, B);

    if (!isfinite(distance) || distance <= 0.0) {
        return 0;
    }

    Circle circle_A = {A, distance};
    Circle circle_B = {B, distance};

    CircleIntersection intersection =
        circle_intersection(circle_A, circle_B);

    if (intersection.type != CIRCLE_INTERSECTION_TWO) {
        return 0;
    }

    Point C = intersection.p1;

    EquilateralTriangle triangle = {
        .A = A,
        .B = B,
        .C = C,
        .circle_A = circle_A,
        .circle_B = circle_B
    };

    *result = triangle;

    return 1;
}

int is_equilateral(EquilateralTriangle triangle) {
    if (!point_is_valid(triangle.A) ||
        !point_is_valid(triangle.B) ||
        !point_is_valid(triangle.C)) {
        return 0;
    }

    double AB = point_distance(triangle.A, triangle.B);
    double AC = point_distance(triangle.A, triangle.C);
    double BC = point_distance(triangle.B, triangle.C);

    if (!isfinite(AB) || !isfinite(AC) ||
        !isfinite(BC) || AB <= 0.0) {
        return 0;
    }

    double tolerance = 1e-9 * AB;

    return fabs(AB - AC) <= tolerance &&
           fabs(AB - BC) <= tolerance;
}

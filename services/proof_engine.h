
#ifndef PROOF_ENGINE_H
#define PROOF_ENGINE_H

#include "../domain/geometry.h"

typedef struct {
    Point A;
    Point B;
    Point C;

    Circle circle_A;
    Circle circle_B;
} EquilateralTriangle;


//Constructs an equilateral triangle on segment AB.
//param A: First endpoint.
//param B: Second endpoint.
//param result: Output triangle and construction circles.
//return: 1 on success, 0 for invalid or degenerate input.
int construct_equilateral_triangle(
    Point A,
    Point B,
    EquilateralTriangle *result
);


//Checks whether a triangle has equal sides.
//param triangle: Triangle to validate.
//:return: 1 if equilateral, 0 otherwise.
int is_equilateral(EquilateralTriangle triangle);

#endif

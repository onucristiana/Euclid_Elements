
#include <assert.h>
#include <math.h>
#include <stdio.h>

#include "../services/proof_engine.h"

void test_construct_equilateral_triangle(void) {
    Point A = {0.0, 0.0};
    Point B = {6.0, 0.0};

    EquilateralTriangle triangle;

    int success =
        construct_equilateral_triangle(A, B, &triangle);

    assert(success == 1);

    assert(is_equilateral(triangle) == 1);

    assert(fabs(triangle.A.x - 0.0) < 1e-9);
    assert(fabs(triangle.B.x - 6.0) < 1e-9);

    assert(fabs(triangle.C.x - 3.0) < 1e-9);
    assert(fabs(fabs(triangle.C.y) - sqrt(27.0)) < 1e-9);
}

void test_identical_points(void) {
    Point A = {2.0, 3.0};

    EquilateralTriangle triangle;

    int success =
        construct_equilateral_triangle(A, A, &triangle);

    assert(success == 0);
}

void test_invalid_point(void) {
    Point A = {NAN, 0.0};
    Point B = {5.0, 0.0};

    EquilateralTriangle triangle;

    int success =
        construct_equilateral_triangle(A, B, &triangle);

    assert(success == 0);
}

void test_null_result(void) {
    Point A = {0.0, 0.0};
    Point B = {5.0, 0.0};

    assert(
        construct_equilateral_triangle(A, B, NULL) == 0
    );
}

void test_non_equilateral_triangle(void) {
    EquilateralTriangle triangle = {
        .A = {0.0, 0.0},
        .B = {4.0, 0.0},
        .C = {0.0, 3.0}
    };

    assert(is_equilateral(triangle) == 0);
}

int main(void) {
    test_construct_equilateral_triangle();
    test_identical_points();
    test_invalid_point();
    test_null_result();
    test_non_equilateral_triangle();

    printf("All proof engine tests passed!\n");

    return 0;
}

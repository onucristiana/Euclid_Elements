#include "raylib.h"

#include "services/proof_engine.h"
#include "ui/proof_view.h"

#include <stdio.h>

int main(void) {
    const int screen_width = 1200;
    const int screen_height = 800;

    Point A = {650.0, 480.0};
    Point B = {850.0, 480.0};

    EquilateralTriangle triangle;

    if (!construct_equilateral_triangle(A, B, &triangle)) {
        fprintf(stderr, "Failed to construct triangle.\n");
        return 1;
    }

    ProofView view;
    proof_view_init(&view, triangle);

    InitWindow(
        screen_width,
        screen_height,
        "Euclid's Elements"
    );

    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        proof_view_update(&view);

        BeginDrawing();

        ClearBackground(RAYWHITE);


        DrawRectangle(
            0, 0, screen_width, 70, DARKBLUE
        );

        DrawText(
            "EUCLID'S ELEMENTS",
            30, 20, 30, WHITE
        );

        DrawLine(
            350, 70, 350, screen_height, LIGHTGRAY
        );

        DrawText(
            "DEPENDENCY GRAPH",
            30, 100, 20, DARKGRAY
        );

        proof_view_draw(&view);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}


#include "raylib.h"

int main(void) {
    const int screen_width = 1200;
    const int screen_height = 800;

    InitWindow(screen_width, screen_height, "Euclid's Elements");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();

        ClearBackground(RAYWHITE);

        DrawRectangle(0, 0, 1200, 70, DARKBLUE);
        DrawText("EUCLID'S ELEMENTS", 30, 20, 30, WHITE);

        DrawLine(350, 70, 350, 800, LIGHTGRAY);

        DrawText("DEPENDENCY GRAPH", 30, 100, 20, DARKGRAY);
        DrawText("INTERACTIVE PROOF", 390, 100, 20, DARKGRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}

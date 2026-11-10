
#include "raylib.h"

#include "services/proof_engine.h"
#include "ui/proof_view.h"
#include "ui/graph_view.h"

#include <stdio.h>

static void draw_selected_node_info(int selected_id) {
    if (selected_id == 1) {
        DrawText("POSTULATE 1", 450, 100, 28, DARKBLUE);
        DrawText("Drawing a straight line", 450, 145, 20, DARKGRAY);

        DrawText(
            "A straight line can be drawn",
            450, 240, 22, BLACK
        );
        DrawText(
            "from any point to any point.",
            450, 275, 22, BLACK
        );

        DrawCircle(650, 450, 6, RED);
        DrawCircle(900, 450, 6, RED);
        DrawLine(650, 450, 900, 450, BLUE);

        DrawText("A", 635, 470, 20, BLACK);
        DrawText("B", 905, 470, 20, BLACK);
    }
    else if (selected_id == 3) {
        DrawText("POSTULATE 3", 450, 100, 28, DARKBLUE);
        DrawText("Drawing a circle", 450, 145, 20, DARKGRAY);

        DrawText(
            "A circle can be drawn with",
            450, 240, 22, BLACK
        );
        DrawText(
            "any center and any radius.",
            450, 275, 22, BLACK
        );

        DrawCircleLines(775, 470, 120, BLUE);
        DrawCircle(775, 470, 6, RED);
        DrawLine(775, 470, 895, 470, DARKGRAY);

        DrawText("O", 755, 485, 20, BLACK);
        DrawText("r", 835, 445, 20, BLACK);
    }
}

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

    InitWindow(screen_width, screen_height, "Euclid's Elements");
    SetTargetFPS(60);

    ProofView view;
    proof_view_init(&view, triangle);

    GraphView graph_view;
    graph_view_init(&graph_view);

    while (!WindowShouldClose()) {
        graph_view_update(&graph_view);

        // Only update the animation when Proposition I.1 is selected
        if (graph_view.selected_node_id == 101) {
            proof_view_update(&view);
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        // Application header
        DrawText("EUCLID'S ELEMENTS", 35, 25, 30, DARKBLUE);
        DrawLine(35, 75, 1165, 75, LIGHTGRAY);

        // Left panel
        DrawRectangle(20, 90, 350, 680, Fade(LIGHTGRAY, 0.18f));
        DrawRectangleLines(20, 90, 350, 680, LIGHTGRAY);
        DrawText("DEPENDENCY GRAPH", 35, 115, 23, DARKBLUE);

        // Right panel
        DrawRectangle(400, 90, 780, 680, Fade(LIGHTGRAY, 0.10f));
        DrawRectangleLines(400, 90, 780, 680, LIGHTGRAY);

        // Draw dependency graph
        graph_view_draw(&graph_view);

        // Display content based on selected node
        if (graph_view.selected_node_id == 101) {
            proof_view_draw(&view);
        } else {
            draw_selected_node_info(graph_view.selected_node_id);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}

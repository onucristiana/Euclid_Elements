
#include "proof_view.h"
#include "raylib.h"
#include <math.h>

#include <stdio.h>

#define MAX_PROOF_STEP 4
#define STEP_DURATION 2.0f

void proof_view_init(
    ProofView *view,
    EquilateralTriangle triangle
) {
    if (view == NULL) {
        return;
    }

    view->triangle = triangle;
    view->current_step = 0;
    view->is_playing = 0;
    view->elapsed_time = 0.0f;
}


void proof_view_next(ProofView *view) {
    if (view == NULL) {
        return;
    }

    if (view->current_step < MAX_PROOF_STEP) {
        view->current_step++;
    }

    view->is_playing = 0;
    view->elapsed_time = 0.0f;
}

void proof_view_previous(ProofView *view) {
    if (view == NULL) {
        return;
    }

    if (view->current_step > 0) {
        view->current_step--;
    }

    view->is_playing = 0;
    view->elapsed_time = 0.0f;
}

void proof_view_toggle_play(ProofView *view) {
    if (view == NULL) {
        return;
    }

    if (view->current_step == MAX_PROOF_STEP) {
        view->current_step = 0;
    }

    view->is_playing = !view->is_playing;
    view->elapsed_time = 0.0f;
}

void proof_view_reset(ProofView *view) {
    if (view == NULL) {
        return;
    }

    view->current_step = 0;
    view->is_playing = 0;
    view->elapsed_time = 0.0f;
}

void proof_view_advance_time(ProofView *view, float delta_time) {
    if (view == NULL || !view->is_playing) {
        return;
    }

    if (!isfinite(delta_time) || delta_time <= 0.0f) {
        return;
    }

    view->elapsed_time += delta_time;

    if (view->elapsed_time >= STEP_DURATION) {
        view->elapsed_time = 0.0f;

        if (view->current_step < MAX_PROOF_STEP) {
            view->current_step++;
        }

        if (view->current_step == MAX_PROOF_STEP) {
            view->is_playing = 0;
        }
    }
}

 ////NAVIGATION


void proof_view_update(ProofView *view) {
    if (view == NULL) {
        return;
    }

    if (IsKeyPressed(KEY_RIGHT)) {
        proof_view_next(view);
    }

    if (IsKeyPressed(KEY_LEFT)) {
        proof_view_previous(view);
    }

    if (IsKeyPressed(KEY_R)) {
        proof_view_reset(view);
    }

    if (IsKeyPressed(KEY_SPACE)) {
        proof_view_toggle_play(view);
    }

    proof_view_advance_time(view, GetFrameTime());
}



////drawing


void proof_view_draw(const ProofView *view) {
    if (view == NULL) {
        return;
    }

    EquilateralTriangle triangle = view->triangle;

    Vector2 A = {
        (float)triangle.A.x,
        (float)triangle.A.y
    };

    Vector2 B = {
        (float)triangle.B.x,
        (float)triangle.B.y
    };

    Vector2 C = {
        (float)triangle.C.x,
        (float)triangle.C.y
    };

    DrawText("PROPOSITION I.1", 450, 100, 28, DARKBLUE);
    DrawText("Construct an equilateral triangle", 450, 145, 20, DARKGRAY);

    // Step 0: Draw segment AB
    if (view->current_step >= 0) {
        DrawLineV(A, B, BLACK);
        DrawCircleV(A, 5, RED);
        DrawCircleV(B, 5, RED);

        DrawText("A", (int)A.x - 15, (int)A.y + 10, 20, BLACK);
        DrawText("B", (int)B.x + 10, (int)B.y + 10, 20, BLACK);
    }

    // Step 1: Draw circle centered at A
    if (view->current_step >= 1) {
        DrawCircleLines(
            (int)A.x,
            (int)A.y,
            (float)triangle.circle_A.radius,
            BLUE
        );
    }

    // Step 2: Draw circle centered at B
    if (view->current_step >= 2) {
        DrawCircleLines(
            (int)B.x,
            (int)B.y,
            (float)triangle.circle_B.radius,
            GREEN
        );
    }

    // Step 3: Show intersection C
    if (view->current_step >= 3) {
        DrawCircleV(C, 6, RED);
        DrawText("C", (int)C.x, (int)C.y - 25, 20, BLACK);
    }

    // Step 4: Complete triangle ABC
    if (view->current_step >= 4) {
        DrawLineV(A, C, BLACK);
        DrawLineV(B, C, BLACK);
    }

    DrawText(
        TextFormat("Step: %d / 4", view->current_step),
        450, 700, 22, DARKGRAY
    );

    DrawText(
        "RIGHT: Next | LEFT: Previous | SPACE: Play/Pause | R: Reset",
        450, 745, 17, DARKGRAY
    );
}


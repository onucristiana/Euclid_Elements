#include "proof_animation.h"
#include <math.h>
#include <stddef.h>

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

    if (!(delta_time > 0.0f && delta_time < INFINITY)) {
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
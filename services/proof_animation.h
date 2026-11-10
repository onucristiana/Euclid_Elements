
#ifndef PROOF_ANIMATION_H
#define PROOF_ANIMATION_H

#include "proof_engine.h"

#include "../domain/geometry.h"

#define MAX_PROOF_STEP 4
#define STEP_DURATION 2.0f

typedef struct {
    EquilateralTriangle triangle;
    int current_step;
    int is_playing;
    float elapsed_time;
} ProofView;

void proof_view_init(ProofView *view, EquilateralTriangle triangle);
void proof_view_next(ProofView *view);
void proof_view_previous(ProofView *view);
void proof_view_toggle_play(ProofView *view);
void proof_view_reset(ProofView *view);
void proof_view_advance_time(ProofView *view, float delta_time);

#endif


#ifndef PROOF_VIEW_H
#define PROOF_VIEW_H

#include "../services/proof_engine.h"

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

void proof_view_update(ProofView *view);
void proof_view_draw(const ProofView *view);

#endif

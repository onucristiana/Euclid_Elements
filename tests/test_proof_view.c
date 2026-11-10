
#include <assert.h>
#include <math.h>
#include <stdio.h>

#include "../ui/proof_view.h"

#define EPSILON 0.0001f

static ProofView create_test_view(void) {
    EquilateralTriangle triangle = {0};

    triangle.A = (Point){0.0, 0.0};
    triangle.B = (Point){2.0, 0.0};
    triangle.C = (Point){1.0, sqrt(3.0)};

    triangle.circle_A = (Circle){
        .center = triangle.A,
        .radius = 2.0
    };

    triangle.circle_B = (Circle){
        .center = triangle.B,
        .radius = 2.0
    };

    ProofView view;
    proof_view_init(&view, triangle);

    return view;
}

// INITIALIZATION

static void test_proof_view_init(void) {
    ProofView view = create_test_view();

    assert(view.current_step == 0);
    assert(view.is_playing == 0);
    assert(fabsf(view.elapsed_time) < EPSILON);

    assert(view.triangle.A.x == 0.0);
    assert(view.triangle.B.x == 2.0);
    assert(view.triangle.C.x == 1.0);

    assert(view.triangle.circle_A.radius == 2.0);
    assert(view.triangle.circle_B.radius == 2.0);
}

static void test_proof_view_init_null(void) {
    EquilateralTriangle triangle = {0};

    proof_view_init(NULL, triangle);
}

// NEXT STEP

static void test_proof_view_next(void) {
    ProofView view = create_test_view();

    proof_view_next(&view);
    assert(view.current_step == 1);

    proof_view_next(&view);
    assert(view.current_step == 2);

    proof_view_next(&view);
    assert(view.current_step == 3);

    proof_view_next(&view);
    assert(view.current_step == 4);
}

static void test_proof_view_next_limit(void) {
    ProofView view = create_test_view();

    for (int i = 0; i < 20; i++) {
        proof_view_next(&view);
    }

    assert(view.current_step == 4);
}

static void test_proof_view_next_stops_playback(void) {
    ProofView view = create_test_view();

    view.is_playing = 1;
    view.elapsed_time = 1.5f;

    proof_view_next(&view);

    assert(view.current_step == 1);
    assert(view.is_playing == 0);
    assert(view.elapsed_time == 0.0f);
}

static void test_proof_view_next_null(void) {
    proof_view_next(NULL);
}

// PREVIOUS STEP

static void test_proof_view_previous(void) {
    ProofView view = create_test_view();

    view.current_step = 3;

    proof_view_previous(&view);
    assert(view.current_step == 2);

    proof_view_previous(&view);
    assert(view.current_step == 1);

    proof_view_previous(&view);
    assert(view.current_step == 0);
}

static void test_proof_view_previous_limit(void) {
    ProofView view = create_test_view();

    for (int i = 0; i < 20; i++) {
        proof_view_previous(&view);
    }

    assert(view.current_step == 0);
}

static void test_proof_view_previous_stops_playback(void) {
    ProofView view = create_test_view();

    view.current_step = 2;
    view.is_playing = 1;
    view.elapsed_time = 1.5f;

    proof_view_previous(&view);

    assert(view.current_step == 1);
    assert(view.is_playing == 0);
    assert(view.elapsed_time == 0.0f);
}

static void test_proof_view_previous_null(void) {
    proof_view_previous(NULL);
}

// PLAY / PAUSE

static void test_proof_view_play(void) {
    ProofView view = create_test_view();

    proof_view_toggle_play(&view);

    assert(view.is_playing == 1);
    assert(view.current_step == 0);
}

static void test_proof_view_pause(void) {
    ProofView view = create_test_view();

    proof_view_toggle_play(&view);
    proof_view_toggle_play(&view);

    assert(view.is_playing == 0);
}

static void test_proof_view_restart_after_finish(void) {
    ProofView view = create_test_view();

    view.current_step = 4;

    proof_view_toggle_play(&view);

    assert(view.current_step == 0);
    assert(view.is_playing == 1);
}

static void test_proof_view_toggle_resets_timer(void) {
    ProofView view = create_test_view();

    view.elapsed_time = 1.5f;

    proof_view_toggle_play(&view);

    assert(view.elapsed_time == 0.0f);
}

static void test_proof_view_toggle_null(void) {
    proof_view_toggle_play(NULL);
}

// RESET

static void test_proof_view_reset(void) {
    ProofView view = create_test_view();

    view.current_step = 3;
    view.is_playing = 1;
    view.elapsed_time = 1.5f;

    proof_view_reset(&view);

    assert(view.current_step == 0);
    assert(view.is_playing == 0);
    assert(view.elapsed_time == 0.0f);
}

static void test_proof_view_reset_null(void) {
    proof_view_reset(NULL);
}

// AUTOMATIC ANIMATION

static void test_advance_time_when_paused(void) {
    ProofView view = create_test_view();

    proof_view_advance_time(&view, 3.0f);

    assert(view.current_step == 0);
    assert(view.elapsed_time == 0.0f);
}

static void test_advance_time_before_interval(void) {
    ProofView view = create_test_view();

    proof_view_toggle_play(&view);
    proof_view_advance_time(&view, 1.0f);

    assert(view.current_step == 0);
    assert(fabsf(view.elapsed_time - 1.0f) < EPSILON);
}

static void test_advance_time_exact_interval(void) {
    ProofView view = create_test_view();

    proof_view_toggle_play(&view);
    proof_view_advance_time(&view, 2.0f);

    assert(view.current_step == 1);
    assert(view.elapsed_time == 0.0f);
}

static void test_advance_time_multiple_calls(void) {
    ProofView view = create_test_view();

    proof_view_toggle_play(&view);

    proof_view_advance_time(&view, 0.5f);
    proof_view_advance_time(&view, 0.5f);
    proof_view_advance_time(&view, 1.0f);

    assert(view.current_step == 1);
    assert(view.elapsed_time == 0.0f);
}

static void test_advance_time_multiple_steps(void) {
    ProofView view = create_test_view();

    proof_view_toggle_play(&view);

    for (int i = 0; i < 4; i++) {
        proof_view_advance_time(&view, 2.0f);
    }

    assert(view.current_step == 4);
    assert(view.is_playing == 0);
}

static void test_advance_time_stops_at_last_step(void) {
    ProofView view = create_test_view();

    view.current_step = 3;
    view.is_playing = 1;

    proof_view_advance_time(&view, 2.0f);

    assert(view.current_step == 4);
    assert(view.is_playing == 0);

    proof_view_advance_time(&view, 2.0f);

    assert(view.current_step == 4);
}

static void test_advance_time_null(void) {
    proof_view_advance_time(NULL, 2.0f);
}


static void test_advance_time_zero(void) {
    ProofView view = create_test_view();

    proof_view_toggle_play(&view);
    proof_view_advance_time(&view, 0.0f);

    assert(view.current_step == 0);
    assert(view.elapsed_time == 0.0f);
}

static void test_advance_time_negative(void) {
    ProofView view = create_test_view();

    proof_view_toggle_play(&view);
    proof_view_advance_time(&view, -1.0f);

    assert(view.current_step == 0);
    assert(view.elapsed_time == 0.0f);
}

static void test_advance_time_nan(void) {
    ProofView view = create_test_view();

    proof_view_toggle_play(&view);
    proof_view_advance_time(&view, NAN);

    assert(view.current_step == 0);
    assert(view.elapsed_time == 0.0f);
}

static void test_advance_time_infinity(void) {
    ProofView view = create_test_view();

    proof_view_toggle_play(&view);
    proof_view_advance_time(&view, INFINITY);

    assert(view.current_step == 0);
    assert(view.elapsed_time == 0.0f);
}

static void test_advance_time_at_final_step(void) {
    ProofView view = create_test_view();

    view.current_step = 4;
    view.is_playing = 1;

    proof_view_advance_time(&view, 2.0f);

    assert(view.current_step == 4);
    assert(view.is_playing == 0);
}


// RUN ALL TESTS

void run_proof_view_tests(void) {
    test_proof_view_init();
    test_proof_view_init_null();

    test_proof_view_next();
    test_proof_view_next_limit();
    test_proof_view_next_stops_playback();
    test_proof_view_next_null();

    test_proof_view_previous();
    test_proof_view_previous_limit();
    test_proof_view_previous_stops_playback();
    test_proof_view_previous_null();

    test_proof_view_play();
    test_proof_view_pause();
    test_proof_view_restart_after_finish();
    test_proof_view_toggle_resets_timer();
    test_proof_view_toggle_null();

    test_proof_view_reset();
    test_proof_view_reset_null();

    test_advance_time_when_paused();
    test_advance_time_before_interval();
    test_advance_time_exact_interval();
    test_advance_time_multiple_calls();
    test_advance_time_multiple_steps();
    test_advance_time_stops_at_last_step();
    test_advance_time_null();

    test_advance_time_zero();
    test_advance_time_negative();
    test_advance_time_nan();
    test_advance_time_infinity();
    test_advance_time_at_final_step();

    printf("All proof view tests passed!\n");
}

#ifdef PROOF_VIEW_TEST_MAIN
int main(void) {
    run_proof_view_tests();
    return 0;
}
#endif

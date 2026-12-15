/* FILE 2 ONLY | game > not sorted yet > not_sorted_yet_39_f2.c */
/* Not sorted yet. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "effect.h"
#include "game.h"
#include "vu0.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 Thing_PickTarget(Thing *t, s32 range);
void func_005B9FC0(Thing *t, s32 motion, f32 start);
void activate_actor_animation_track_banks(Thing *t);
void func_005B9910(Thing *t);
void rotate_variant_e_followup_state_using_category_cycle_candidate(Thing *t);
s16 func_00603480(void);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);

void func_005BA1B0(Thing *t);
void func_005B9AF0(Thing *t, s32 a, s32 b);

void func_00340210(s16 rx, s16 ry, s16 rz, Mat44 *m);
void build_variant_e_rotation_from_three_unsigned_turn_angles_candidate(s16 rx, s16 ry, s16 rz, Mat44 *m);

/* A moving thing, with the pending offsets that include/thing.h does not have yet. */
typedef struct {
    u8 pad0[8];
    u8 act[4];          /* 0x08 */
    u8 padC[0x38 - 0xC];
    f32 pos[3];         /* 0x38 */
    u8 pad44[0x50 - 0x44];
    f32 mtx[16];        /* 0x50 */
    s16 rot[3];         /* 0x90 */
    u8 pad96[0xD8 - 0x96];
    f32 velocity[3];    /* 0xD8 */
    f32 push[3];        /* 0xE4 */
} StepView;

/* Idles with motion 0 for a random number of loops, then picks the next idle step
   (rotate_variant_e_followup_state_using_category_cycle_candidate). Once it has a target, or its countdown unk12 runs,
   it goes after it (func_005B9910): at once for the countdown, after a short wait for the target. */
void func_005B5C60(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = func_00603480();
        func_005B9FC0(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (t->unk12 != 0) {
            func_005B9910(t);
            break;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            n = t->unkE - 1;
            t->unkE = n;
            if (n < 0) {
                rotate_variant_e_followup_state_using_category_cycle_candidate(t);
            }
            break;
        }
        if (Thing_PickTarget(t, 0xFA)) {
            t->act[2]++;
            FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->unkC86);
        }
        break;
    case 2:
        if (t->unk12 != 0) {
            func_005B9910(t);
        } else {
            n = FIELD(t, s16, 0xC) - 1;
            FIELD(t, s16, 0xC) = n;
            if (n < 0) {
                if (Thing_PickTarget(t, 0xFA)) {
                    func_005B9910(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Idles with motion 1 once, then picks the next idle step
   (rotate_variant_e_followup_state_using_category_cycle_candidate). Once it has a target, or its countdown unk12 runs,
   it goes after it (func_005B9910): at once for the countdown, after a short wait for the target. */
void func_005B5DE0(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005B9FC0(t, 1, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (t->unk12 != 0) {
            func_005B9910(t);
            break;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            rotate_variant_e_followup_state_using_category_cycle_candidate(t);
            break;
        }
        if (Thing_PickTarget(t, 0xFA)) {
            t->act[2]++;
            FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->unkC86);
        }
        break;
    case 2:
        if (t->unk12 != 0) {
            func_005B9910(t);
        } else {
            n = FIELD(t, s16, 0xC) - 1;
            FIELD(t, s16, 0xC) = n;
            if (n < 0) {
                if (Thing_PickTarget(t, 0xFA)) {
                    func_005B9910(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

void func_005B5F30(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005B9FC0(t, 2, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (t->unk12 != 0) {
            func_005B9910(t);
            break;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            rotate_variant_e_followup_state_using_category_cycle_candidate(t);
            break;
        }
        if (Thing_PickTarget(t, 0xFA)) {
            t->act[2]++;
            FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(FIELD(t, u8, 0xCA2));
        }
        break;
    case 2:
        if (t->unk12 != 0) {
            func_005B9910(t);
        } else {
            n = FIELD(t, s16, 0xC) - 1;
            FIELD(t, s16, 0xC) = n;
            if (n < 0) {
                if (Thing_PickTarget(t, 0xFA)) {
                    func_005B9910(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Idles with motion 6 for a random number of loops, then picks the next idle step
   (rotate_variant_e_followup_state_using_category_cycle_candidate). Once it has a target, or its countdown unk12 runs,
   it goes after it (func_005B9910): at once for the countdown, after a short wait for the target. */
void func_005B64D0(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = func_00603480();
        func_005B9FC0(t, 6, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (t->unk12 != 0) {
            func_005B9910(t);
            break;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            n = t->unkE - 1;
            t->unkE = n;
            if (n < 0) {
                rotate_variant_e_followup_state_using_category_cycle_candidate(t);
            }
            break;
        }
        if (Thing_PickTarget(t, 0xFA)) {
            t->act[2]++;
            FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->unkC86);
        }
        break;
    case 2:
        if (t->unk12 != 0) {
            func_005B9910(t);
        } else {
            n = FIELD(t, s16, 0xC) - 1;
            FIELD(t, s16, 0xC) = n;
            if (n < 0) {
                if (Thing_PickTarget(t, 0xFA)) {
                    func_005B9910(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Starts motion 7, then moves the actor to action 1, substate 8 once it passes frame 20. */
void func_005B6650(Thing *t) {
    /* match: stored through an integer address, so the later byte stores do not share its register. */
    *(u8 *)((s32)t + 0xC9E) = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005B9FC0(t, 7, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->layers[0].unk0 < 20.0f)) {
            t->unkC82 = 0;
            func_005B9AF0(t, 1, 8);
        }
        break;
    }
}

/* Slides the actor up to a height limit while its rotation eases back, then moves to action 5, substate 3. */
void func_005B6EA0(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA5 = 1;
        t->unkCC = 0.0f;
        t->unkD4 = 0.0f;
        t->unkD0 = 2.5f;
        break;
    case 1:
        t->unkC82 = 1;
        if (!(t->pos[1] < (f32)0x5DC + t->pushB.unk6)) {
            t->act[0] = 5;
            t->act[1] = 3;
            t->act[2] = 0;
            t->act[3] = 0;
            return;
        }
        func_005BA1B0(t);
        /* match: the implicit test gives the compare operand order of the original. */
        if ((f32)0x6A4 + t->pushB.unk6) {
            t->pos[1] += t->unkD0;
            n = t->rot[0] - 0x400;
            t->rot[0] = n;
            if (n < -0xFFF) {
                t->rot[0] = -0x1000;
            }
        } else {
            n = t->rot[0] + 0x400;
            t->rot[0] = n;
            if (n >= 0) {
                t->rot[0] = 0;
            }
        }
        n = t->rot[2];
        if (n > 0) {
            n -= 0x400;
            t->rot[2] = n;
            if (n <= 0) {
                t->rot[2] = 0;
            }
        } else {
            n += 0x400;
            t->rot[2] = n;
            if (n >= 0) {
                t->rot[2] = 0;
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Moves a thing by its velocity turned to its heading plus its push, clears both, and copies the new position into its
   matrix. */
void func_005BA330(StepView *t) {
    f32 *m = t->mtx;
    f32 turned[3];

    flmatInit(m);
    if (t->act[0] == 2) {
        func_00340210(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)m);
    } else {
        build_variant_e_rotation_from_three_unsigned_turn_angles_candidate(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)m);
    }
    flvecApplyMat33(turned, t->velocity, m);
    t->pos[0] = t->pos[0] + (turned[0] + t->push[0]);
    t->pos[1] = t->pos[1] + (turned[1] + t->push[1]);
    t->pos[2] = t->pos[2] + (turned[2] + t->push[2]);
    t->velocity[2] = 0.0f;
    t->velocity[1] = 0.0f;
    t->velocity[0] = 0.0f;
    t->push[2] = 0.0f;
    t->push[1] = 0.0f;
    t->push[0] = 0.0f;
    m[12] = t->pos[0];
    m[13] = t->pos[1];
    m[14] = t->pos[2];
}

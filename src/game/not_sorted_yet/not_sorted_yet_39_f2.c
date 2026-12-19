/* FILE 2 ONLY | game > not sorted yet > not_sorted_yet_39_f2.c */
/* The crow's idle and take-off steps for File 2, which File 1 keeps in crow.c. Which step each function runs (act[0] is
 * 1, moving; act[1] is the step):
 *   step 0 Crow_MoveStep0F2, 1 Crow_MoveStep1F2, 2 Crow_MoveStep2F2, 6 Crow_MoveStep6F2, 7 Crow_TakeOffStepF2,
 *   10 Crow_ClimbAwayStepF2.
 * Crow_ApplyVelocityAndPush moves the crow each frame. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "effect.h"
#include "game.h"
#include "vu0.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 Thing_PickTarget(Thing *t, s32 range);
void Crow_SetMotion(Thing *t, s32 motion, f32 start);
void activate_actor_animation_track_banks(Thing *t);
void Crow_TakeOffOrChooseNextStepF2(Thing *t);
void Crow_ChooseNextMoveStep(Thing *t);
s16 Enemy_RandomWaitFrames(void);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);

void Crow_MoveByMotionStepF2(Thing *t);
void Crow_StartActionF2(Thing *t, s32 a, s32 b);

void Mtx_RotAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Actor_BuildRotationFromTurns();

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

/* Action 1, step 0: stands in motion 0 until its timer runs out and then moves on to another step. When it notices
   someone it waits out a reaction time and goes for them if they are still there; a set timer sends it off at once.
   File 2 only. */
void Crow_MoveStep0F2(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->timer1 = Enemy_RandomWaitFrames();
        Crow_SetMotion(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (t->timer3 != 0) {
            Crow_TakeOffOrChooseNextStepF2(t);
            break;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            n = t->timer1 - 1;
            t->timer1 = n;
            if (n < 0) {
                Crow_ChooseNextMoveStep(t);
            }
            break;
        }
        if (Thing_PickTarget(t, 0xFA)) {
            t->act[2]++;
            t->timer0 = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->waitRow);
        }
        break;
    case 2:
        if (t->timer3 != 0) {
            Crow_TakeOffOrChooseNextStepF2(t);
        } else {
            n = t->timer0 - 1;
            t->timer0 = n;
            if (n < 0) {
                if (Thing_PickTarget(t, 0xFA)) {
                    Crow_TakeOffOrChooseNextStepF2(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Action 1, step 1: as step 0, but plays motion 1 once instead of waiting for a timer.
   File 2 only. */
void Crow_MoveStep1F2(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Crow_SetMotion(t, 1, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (t->timer3 != 0) {
            Crow_TakeOffOrChooseNextStepF2(t);
            break;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            Crow_ChooseNextMoveStep(t);
            break;
        }
        if (Thing_PickTarget(t, 0xFA)) {
            t->act[2]++;
            t->timer0 = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->waitRow);
        }
        break;
    case 2:
        if (t->timer3 != 0) {
            Crow_TakeOffOrChooseNextStepF2(t);
        } else {
            n = t->timer0 - 1;
            t->timer0 = n;
            if (n < 0) {
                if (Thing_PickTarget(t, 0xFA)) {
                    Crow_TakeOffOrChooseNextStepF2(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Action 1, step 2: as step 1, with motion 2.
   File 2 only. */
void Crow_MoveStep2F2(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Crow_SetMotion(t, 2, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (t->timer3 != 0) {
            Crow_TakeOffOrChooseNextStepF2(t);
            break;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            Crow_ChooseNextMoveStep(t);
            break;
        }
        if (Thing_PickTarget(t, 0xFA)) {
            t->act[2]++;
            t->timer0 = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->waitRow);
        }
        break;
    case 2:
        if (t->timer3 != 0) {
            Crow_TakeOffOrChooseNextStepF2(t);
        } else {
            n = t->timer0 - 1;
            t->timer0 = n;
            if (n < 0) {
                if (Thing_PickTarget(t, 0xFA)) {
                    Crow_TakeOffOrChooseNextStepF2(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Action 1, step 6: as step 0, with motion 6.
   File 2 only. */
void Crow_MoveStep6F2(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->timer1 = Enemy_RandomWaitFrames();
        Crow_SetMotion(t, 6, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (t->timer3 != 0) {
            Crow_TakeOffOrChooseNextStepF2(t);
            break;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            n = t->timer1 - 1;
            t->timer1 = n;
            if (n < 0) {
                Crow_ChooseNextMoveStep(t);
            }
            break;
        }
        if (Thing_PickTarget(t, 0xFA)) {
            t->act[2]++;
            t->timer0 = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->waitRow);
        }
        break;
    case 2:
        if (t->timer3 != 0) {
            Crow_TakeOffOrChooseNextStepF2(t);
        } else {
            n = t->timer0 - 1;
            t->timer0 = n;
            if (n < 0) {
                if (Thing_PickTarget(t, 0xFA)) {
                    Crow_TakeOffOrChooseNextStepF2(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Action 1, step 7: the crow takes off. It plays motion 7 up to frame 20 and goes on to step 8.
   File 2 only. */
void Crow_TakeOffStepF2(Thing *t) {
    /* match: stored through an integer address, so the later byte stores do not share its register. */
    *(u8 *)((s32)t + 0xC9E) = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Crow_SetMotion(t, 7, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->layers[0].frame < 20.0f)) {
            t->unkC82 = 0;
            Crow_StartActionF2(t, 1, 8);
        }
        break;
    }
}

/* Action 1, step 10: climbs away until it is high above its floor value, easing its tilt back, then goes to action
   5, step 3 (hidden).
   File 2 only. */
void Crow_ClimbAwayStepF2(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->noFloor = 1;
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
        Crow_MoveByMotionStepF2(t);
        /* @bug: the sum of the limit 0x6A4 and the height offset is tested for non-zero, so it is always true and the
           else branch never runs; a comparison of the crow's height with that sum was probably meant.
           match: the implicit test gives the compare operand order of the original. */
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

/* Moves the crow by its velocity turned to its heading plus its push, clears both and copies its new position into
   its matrix.
   File 2 only. */
void Crow_ApplyVelocityAndPush(StepView *t) {
    f32 *m = t->mtx;
    f32 turned[3];

    flmatInit(m);
    if (t->act[0] == 2) {
        Mtx_RotAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)m);
    } else {
        Actor_BuildRotationFromTurns(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)m);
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

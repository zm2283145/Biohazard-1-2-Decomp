/* BOTH GAMES | game > enemies > crow > crow_idle_steps_and_helpers.c */
/* The crow (enemy type 5): steps 3 and 4 of its moving action, which play one motion and then pick the next step, with
   the helpers for the floor below it, a vector and a rotation matrix. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "talkcond.h"
#include "gamedecl.h"
#include "vu0.h"
#include "crow.h"
#include "enemy_update.h"

s32 Thing_PickTarget(Thing *t, s32 a);
void activate_actor_animation_track_banks(void *o);   /* a DrawObjFull or a Thing */
s8 tick_actor_animation_tracks_candidate(void *o, f32 speed);   /* a DrawObjFull or a Thing */
void func_003404F0(f32 *out, f32 *a, f32 *b);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);

/* Action 1, step 3: plays motion 3 once, then picks the next step, or waits and goes for a target that has come within
   250 units.
   File 1 only. */
void Crow_MoveStep3(Thing *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Crow_SetMotion(o, 3, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (o->timer3 != 0) {
            Crow_TakeOffOrChooseNextStep(o);
        } else if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Crow_ChooseNextMoveStep(o);
        } else if (Thing_PickTarget(o, 250)) {
            o->act[2]++;
            o->timer0 = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(o->waitRow);
        }
        break;
    case 2:
        if (o->timer3 != 0) {
            Crow_TakeOffOrChooseNextStep(o);
        } else {
            t = o->timer0 - 1;
            o->timer0 = t;
            if (t < 0) {
                if (Thing_PickTarget(o, 250)) {
                    Crow_TakeOffOrChooseNextStep(o);
                } else {
                    o->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Action 1, step 4: the same as step 3, with motion 4.
   File 1 only. */
void Crow_MoveStep4(Thing *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Crow_SetMotion(o, 4, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (o->timer3 != 0) {
            Crow_TakeOffOrChooseNextStep(o);
        } else if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Crow_ChooseNextMoveStep(o);
        } else if (Thing_PickTarget(o, 250)) {
            o->act[2]++;
            o->timer0 = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(o->waitRow);
        }
        break;
    case 2:
        if (o->timer3 != 0) {
            Crow_TakeOffOrChooseNextStep(o);
        } else {
            t = o->timer0 - 1;
            o->timer0 = t;
            if (t < 0) {
                if (Thing_PickTarget(o, 250)) {
                    Crow_TakeOffOrChooseNextStep(o);
                } else {
                    o->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Returns the height of the floor under the crow when something blocks the line 3000 units straight down from it, else
   -1.
   File 1 only. */
f32 Crow_FindFloorBelow(DrawObjFull *o) {
    u8 kind; /* match: declared before v, which puts it at the top of the frame. */
    f32 v[3];

    v[0] = 0;
    v[1] = -3000.0f;
    v[2] = 0;
    func_003404F0(v, v, o->pos);
    if (Coll_IsLineBlocked(o->pos, v, 0xFF, 0x81) == 1) {
        return Coll_GetFloorHeight(o->pos, &kind, 0xFF);
    }
    return -1.0f;
}

/* Sets the x, y and z of a vector.
   Both games. */
// src: MH1 0x001207D0
void SetVector(Vec3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

/* Builds the rotation matrix for three angles, in units of 0x10000 to a full turn.
   Both games. */
void Actor_BuildRotationFromTurns(s32 rx, s32 ry, s32 rz, f32 *m) {
    f32 x = flConvertStoR((u16)rx);
    f32 y = flConvertStoR((u16)ry);
    f32 z = flConvertStoR((u16)rz);

    flmatRotZXY33(m, x, y, z);
}

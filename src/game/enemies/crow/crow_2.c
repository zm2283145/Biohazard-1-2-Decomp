/* BOTH GAMES | game > enemies > crow > crow_2.c */
/* Crow (type 5). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "talkcond.h"
#include "gamedecl.h"
#include "vu0.h"

s32 Thing_PickTarget(Thing *t, s32 a);
void activate_actor_animation_track_banks(void *o);   /* a DrawObjFull or a Thing */
void choose_variant_e_state7_or_rotate_followup_candidate(Thing *t);
void func_005B4600(Thing *t, s32 motion, f32 start);
void rotate_variant_e_followup_state_using_category_cycle_candidate(Thing *t);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
s8 tick_actor_animation_tracks_candidate(void *o, f32 speed);   /* a DrawObjFull or a Thing */
void func_3404F0(f32 *out, f32 *a, f32 *b);
s32 Coll_IsLineBlocked(const f32 *from, const f32 *to, s32 a, s32 b);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);

/* Plays motion 3: picks the next state at the end of a loop, or waits and then goes for a target that has come within
   0xFA. */
void variant_e_motion3_boundary(Thing *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        func_005B4600(o, 3, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (o->unk12 != 0) {
            choose_variant_e_state7_or_rotate_followup_candidate(o);
        } else if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            rotate_variant_e_followup_state_using_category_cycle_candidate(o);
        } else if (Thing_PickTarget(o, 0xFA)) {
            o->act[2]++;
            FIELD(o, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(o->unkC86);
        }
        break;
    case 2:
        if (o->unk12 != 0) {
            choose_variant_e_state7_or_rotate_followup_candidate(o);
        } else {
            t = FIELD(o, s16, 0xC) - 1;
            FIELD(o, s16, 0xC) = t;
            if (t < 0) {
                if (Thing_PickTarget(o, 0xFA)) {
                    choose_variant_e_state7_or_rotate_followup_candidate(o);
                } else {
                    o->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* The same as variant_e_motion3_boundary, with motion 4. */
void variant_e_motion4_boundary(Thing *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        func_005B4600(o, 4, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (o->unk12 != 0) {
            choose_variant_e_state7_or_rotate_followup_candidate(o);
        } else if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            rotate_variant_e_followup_state_using_category_cycle_candidate(o);
        } else if (Thing_PickTarget(o, 0xFA)) {
            o->act[2]++;
            FIELD(o, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(o->unkC86);
        }
        break;
    case 2:
        if (o->unk12 != 0) {
            choose_variant_e_state7_or_rotate_followup_candidate(o);
        } else {
            t = FIELD(o, s16, 0xC) - 1;
            FIELD(o, s16, 0xC) = t;
            if (t < 0) {
                if (Thing_PickTarget(o, 0xFA)) {
                    choose_variant_e_state7_or_rotate_followup_candidate(o);
                } else {
                    o->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Returns the height of the floor under the actor when something blocks the line 3000 units straight down, else -1. */
f32 query_variant_e_support_below_actor(DrawObjFull *o) {
    u8 kind; /* match: declared before v, which puts it at the top of the frame. */
    f32 v[3];

    v[0] = 0;
    v[1] = -3000.0f;
    v[2] = 0;
    func_3404F0(v, v, o->unk38);
    if (Coll_IsLineBlocked(o->unk38, v, 0xFF, 0x81) == 1) {
        return Coll_GetFloorHeight(o->unk38, &kind, 0xFF);
    }
    return -1.0f;
}

/* Sets a vector's x, y and z. */
// src: MH1 0x001207D0
void SetVector(Vec3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

/* The rotation matrix for three angles (0x10000 a turn). */
void build_variant_e_rotation_from_three_unsigned_turn_angles_candidate(s32 rx, s32 ry, s32 rz, f32 *m) {
    f32 x = flConvertStoR((u16)rx);
    f32 y = flConvertStoR((u16)ry);
    f32 z = flConvertStoR((u16)rz);

    flmatRotZXY33(m, x, y, z);
}

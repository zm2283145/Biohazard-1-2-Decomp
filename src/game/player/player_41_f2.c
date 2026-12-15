/* FILE 2 ONLY | game > player > player_41_f2.c */
/* Player. */

#include "common.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "actor_f2.h"
#include "thing.h"
#include "job.h"
#include "options.h"
#include "vu0.h"

void func_003404F0(f32 *out, f32 *a, f32 *b);
void activate_actor_animation_track_banks(ActorF2 *o);
s8 tick_actor_animation_tracks_candidate(ActorF2 *o, f32 speed);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(ActorF2 *o, s32 id);

void func_00340560(Vec3 *out, Vec3 *a, Vec3 *b);

/* The action, position and heading the actor saved, as thing.h names them for File 1 (0x18 lower there). */
typedef struct {
    u8 pad0[0xCBC];
    Vec3 unkCA4;        /* 0xCBC: the position to restore */
    Vec3 unkCB0;        /* 0xCC8: the way to it */
    u8 padCD4[2];
    s16 unkCBE;         /* 0xCD6: the heading to restore */
    s16 unkCC0;         /* 0xCD8: the turn to it */
    u8 unkCC2[4];       /* 0xCDA: the saved action, its step and sub-steps */
    u8 padCDE[4];
    u8 unkCCA;          /* 0xCE2: which of two ranges it is in */
} SavedPlace;
void func_00340210(s32 rx, s32 ry, s32 rz, Mat44 *m);
void build_variant_e_rotation_from_three_unsigned_turn_angles_candidate(s16 rx, s16 ry, s16 rz, Mat44 *m);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
void func_3404F0(f32 *out, f32 *a, f32 *b);

extern u8 D_0048BF50[];
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void Job_Clear(Job *j);

/* Moves the actor to its saved position and heading over 20 frames, playing motion 9 (far) or 8 (near), then puts its
   saved action back. */
void func_0062B5F0(ActorF2 *o) {
    o->unk546 = 5;
    o->unkC9E = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unkCD4 = 0x14;
        o->unkCC8[0] /= o->unkCD4;
        o->unkCC8[1] /= o->unkCD4;
        o->unkCC8[2] /= o->unkCD4;
        o->unkCD8 /= o->unkCD4;
        if (o->unkCE2 != 0) {
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 9);
            activate_actor_animation_track_banks(o);
        } else {
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 8);
            activate_actor_animation_track_banks(o);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        func_003404F0(o->pos, o->unkCC8, o->pos);
        o->rot[1] = o->rot[1] + o->unkCD8;
        if (--o->unkCD4 <= 0) {
            *(Vec3 *)o->pos = *(Vec3 *)o->unkCBC;
            o->rot[1] = o->unkCD6;
            o->act[0] = o->unkCDA[0];
            o->act[1] = o->unkCDA[1];
            o->act[2] = o->unkCDA[2];
            o->act[3] = o->unkCDA[3];
            o->unkC = o->unkCDE;
            o->unkE = o->unkCE0;
        }
        break;
    }
}

/* When the actor's saved action is 1 and its step one of those listed, works out the way and the turn back to the
   saved position; returns 1 when it is between 10 and 500 units away. */
s32 func_0065B580(Thing *t) {
    SavedPlace *v = (SavedPlace *)t;
    s32 r = 0;
    f32 d;

    if (v->unkCC2[0] == 1) {
        switch (v->unkCC2[1]) {
        case 0:
        case 1:
        case 3:
        case 5:
        case 6:
        case 8:
        case 9:
        case 11:
        case 12:
        case 13:
            func_00340560(&v->unkCB0, &v->unkCA4, (Vec3 *)t->pos);
            d = flvecCalcLength(&v->unkCB0);
            v->unkCC0 = v->unkCBE - t->rot[1];
            if (d <= 10.0f || !(d < 500.0f)) {
                r = 0;
            } else {
                v->unkCCA = 0;
                r = 1;
            }
            break;
        }
    }
    return r;
}

/* Applies the pending deltas of a variant E actor: builds its matrix from its three angles (the turn-angle builder unless its first state byte is 2), moves the position by the local delta turned by the matrix plus the world delta, clears both deltas and writes the new position into the matrix. */
void func_006F77F0(DrawObjFull *o) {
    f32 moved[3];
    Mat44 *m = (Mat44 *)o->unk50;

    flmatInit(m->m[0]);
    if (o->act[0] == 2) {
        func_00340210(o->unk90, o->unk92, o->unk94, m);
    } else {
        build_variant_e_rotation_from_three_unsigned_turn_angles_candidate(o->unk90, o->unk92, o->unk94, m);
    }
    flvecApplyMat33(moved, o->unkD8, m->m[0]);
    o->unk38[0] += moved[0] + o->unkE4[0];
    o->unk38[1] += moved[1] + o->unkE4[1];
    o->unk38[2] += moved[2] + o->unkE4[2];
    o->unkD8[0] = o->unkD8[1] = o->unkD8[2] = 0;
    o->unkE4[0] = o->unkE4[1] = o->unkE4[2] = 0.0f;
    m->m[3][0] = o->unk38[0];
    m->m[3][1] = o->unk38[1];
    m->m[3][2] = o->unk38[2];
}

/* Traces a segment of `length` forward from a variant E actor's position, turned by its pitch and its heading plus yawOffset, against the room; when it hits, returns 1 with the surface normal in `normal` and the hit point in `hit`. */
s32 func_006F78F0(DrawObjFull *o, f32 *normal, f32 *hit, s16 yawOffset, f32 length) {
    s32 kind;
    f32 point[3];
    f32 forward[3];
    f32 end[3];
    Mat44 m;
    s16 pitch = o->unk90;
    s16 yaw = o->unk92 + yawOffset;

    forward[2] = length;
    forward[1] = 0;
    forward[0] = 0;
    flmatInit(m.m[0]);
    func_00340210((s16)pitch, (s16)yaw, 0, &m);
    flvecApplyMat33(end, forward, m.m[0]);
    func_3404F0(end, end, o->unk38);
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(o->unk38, end, point, forward, 0x20FFFF, 0, &kind) != 0) {
        *(Vec3 *)normal = *(Vec3 *)forward;
        *(Vec3 *)hit = *(Vec3 *)point;
        return 1;
    }
    return 0;
}

/* Job: goes on to state 3, keeping the state it was in as its step, while the character has flag 0x40 of unkBA4 (a
   partner also has to be in room unk22); otherwise clears its two player flags and ends. */
void func_006FC230(Job *j, DrawObjFull *a) {
    if ((a->isNpc == 0 || a->unk1E2 == D_00306590.unk22) && D_0048BF50[0] == 0 && (a->unkBA4 & 0x40)) {
        j->step = j->unk3;
        j->unk3 = 3;
        return;
    }
    PlayerFlag_Put(j->args[0], 0, j->player);
    PlayerFlag_Put(j->args[1], 0, j->player);
    Job_Clear(j);
}

/* When the actor's saved action is 1 and its step one of those listed, works out the way and the turn back to the
   saved position; returns 1 when it is between 10 and 500 units away. */
s32 func_007100D0(Thing *t) {
    SavedPlace *v = (SavedPlace *)t;
    s32 r = 0;
    f32 d;

    if (v->unkCC2[0] == 1) {
        switch (v->unkCC2[1]) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
            func_00340560(&v->unkCB0, &v->unkCA4, (Vec3 *)t->pos);
            d = flvecCalcLength(&v->unkCB0);
            v->unkCC0 = v->unkCBE - t->rot[1];
            if (d <= 10.0f || !(d < 500.0f)) {
                r = 0;
            } else {
                v->unkCCA = 0;
                r = 1;
            }
            break;
        }
    }
    return r;
}

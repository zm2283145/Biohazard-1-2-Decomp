/* FILE 2 ONLY | game > enemies > giant bee > giant_bee_4_f2.c */
/* Giant bee (type 6). */

#include "common.h"
#include "thing.h"
#include "vu0.h"

/* The bee's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xD40];
    f32 floorY;              /* 0xD40: the height of the floor below it */
    u8 padD44[0xD48 - 0xD44];
    Vec3 swoop;              /* 0xD48: its movement while it swoops */
    u8 padD54[0xD70 - 0xD54];
    s16 swoopTimer;          /* 0xD70 */
} GiantBee;

extern f32 D_00239E18; /* 2 pi */
extern Vec3 D_006FC240;

void activate_actor_animation_track_banks(Thing *t);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, u8 id, s32 a);
void ensure_actor_6c_motion_without_blend(Thing *t, s32 motion, f32 start);
void func_003404F0(f32 *out, f32 *a, f32 *b);
void request_spatial_actor_sound_bank12(Thing *t, s32 id, s32 a);
s16 S16_ClampAbs(s16 v, s16 limit);
void select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(Thing *t, s32 motion, f32 start);
void select_actor_6c_primary_one_variant_default_four_or_e_candidate(Thing *t);
s32 test_entity_reference_descriptor_resolves_to_object_candidate(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */
s32 trace_actor_6c_pitch_yaw_offset_ray_for_surface_normal_and_point_candidate(Thing *t, Vec3 *normalOut,
                                                                               Vec3 *pointOut, s32 yawOffset, f32 len);

/* Action 2. Darts at its target: rises and turns to its target for 15 frames, darts along its heading for up to 10
   frames or until it meets something, then turns round and moves on. */
void func_00695660(Thing *t) {
    Vec3 normal;
    Vec3 point;
    Vec3 v;
    void *target = t->target;

    t->unkBA3 = 3;
    t->unkBA5 = 1;
    if (target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            t->unkE = 15;
            t->unkD0 = 2.0f;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 8, 0.0f);
            activate_actor_animation_track_banks(t);
            break;
        case 1:
            tick_actor_animation_tracks_candidate(t, 1.0f);
            t->pos[1] += t->unkD0;
            t->rot[1] += S16_ClampAbs(t->unkBD8, 0x800);
            if (--t->unkE <= 0) {
                t->act[2]++;
                select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0xB, 0.0f);
                activate_actor_animation_track_banks(t);
            }
            break;
        case 2:
            tick_actor_animation_tracks_candidate(t, 1.0f);
            if (!(t->layers[0].unk0 < 24.0f)) {
                t->act[2]++;
                v = D_006FC240;
                flvecRotY(&v.x, D_00239E18 * (f32)(s32)(u16)t->rot[1] / 65536.0f);
                *(Vec3 *)&t->unkCC = v;
                t->unkE = 10;
                t->parts[33] &= 0xFE;
                attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x6D, 1);
            }
            break;
        case 3:
            tick_actor_animation_tracks_candidate(t, 1.0f);
            func_003404F0(t->pos, t->pos, &t->unkCC);
            if (t->unk174 != 0xFF) {
                if (!(t->unk170 < t->pos[1])) {
                    t->pos[1] = t->unk170;
                }
            }
            if (test_entity_reference_descriptor_resolves_to_object_candidate(t)) {
                t->act[2]++;
                t->parts[33] |= 1;
                request_spatial_actor_sound_bank12(t, 8, 0);
                select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0xC, 0.0f);
            } else if (--t->unkE <= 0 || trace_actor_6c_pitch_yaw_offset_ray_for_surface_normal_and_point_candidate(
                                             t, &normal, &point, 0, 50.0f)) {
                t->act[2]++;
                t->parts[33] |= 1;
                select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0xC, 0.0f);
            }
            break;
        case 4:
            if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
                t->rot[1] += (s16)0x8000;
                ensure_actor_6c_motion_without_blend(t, 2, 48.0f);
                select_actor_6c_primary_one_variant_default_four_or_e_candidate(t);
            }
            break;
        }
    }
}

/* Swoops: moves it along its heading by an offset that swings up and down every 12 frames and speeds up to 40 a frame,
   but not through the floor below it. */
void integrate_actor_6c_rotated_oscillating_local_displacement_candidate(Thing *t) {
    GiantBee *bee = (GiantBee *)t;
    Vec3 d;

    bee->swoop.y += t->unkD0;
    if (--bee->swoopTimer <= 0) {
        bee->swoopTimer = 12;
        t->unkD0 = -t->unkD0;
    }
    bee->swoop.z += t->unkD4;
    if (!(bee->swoop.z < 40.0f)) {
        bee->swoop.z = 40.0f;
    }
    d = bee->swoop;
    flvecRotY(&d.x, D_00239E18 * (f32)(s32)(u16)t->unk9A / 65536.0f);
    t->pos[0] += d.x;
    t->pos[1] += d.y;
    t->pos[2] += d.z;
    if (t->unk174 != 0xFF && t->pos[1] < bee->floorY) {
        t->pos[1] = bee->floorY;
    }
}

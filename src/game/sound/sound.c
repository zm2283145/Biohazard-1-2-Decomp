/* BOTH GAMES | game > sound > sound.c */
/* Sound. */

#include "common.h"
#include "thing.h"
#include "enemy_splash.h"
#include "object.h"
#include "game.h"
#include "gamedecl.h"
#include "ver.h"
#include "options.h"
#include "job.h"
#include "zone.h"
#include "item.h"
#include "model.h"
#include "effect.h"
#include "vu0.h"

extern u16 D_0023BBA4;          /* the frame counter */
void crossing_gated_actor_action_from_saved_abb_byte_candidate(s32 frame, Thing *t, f32 speed);
s32 crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(s32 frame, Thing *t, s32 sound, s32 vary,
    f32 speed);
s32 crossing_gated_collision_flag_and_descriptor_update_candidate(s32 frame, Thing *t, s8 mode, s32 sound, f32 speed);
void crossing_gated_surface_audio_and_bank_one_variant_candidate(s32 frame, Thing *t, s32 kind, f32 speed);
void request_actor_sound_on_primary_animation_frame_crossing_candidate(s32 frame, Thing *t, s32 sound, s32 range,
    f32 speed);
void request_spatial_actor_sound_bank12(Thing *t, s32 sound, s32 a);

/* The switches' keyframes (a value at a frame) and timed events. */
typedef struct {
    f32 v;
    s32 t;
} SwitchKey;

#define RPART(k) ((Mat44 *)(r + (k) * 0x40 + 0xB20))

/* A task (create_callback_task's) that turns room model `model` by the keyframes D_0023AB00 (with
   D_0023AB04's timing) while go is 1, then puts the model's matrix back. */
typedef struct {
    u8 unk0[6];
    u8 model;           /* 0x06 */
    u8 unk7;
    u8 state;           /* 0x08 */
    u8 unk9[3];
    s16 frame;          /* 0x0C */
    s16 key;            /* 0x0E */
    s16 go;             /* 0x10 */
    u8 unk12[0x30 - 0x12];
    Mat44 mtx;          /* 0x30 */
} TurnTask;

/* The room's animated textures and such (D_00470090). */
extern u8 D_00470090[0x6D40];
extern SwitchKey *D_0023AB00;
extern SwitchKey *D_0023AB04;
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void unbind_model_slot_and_clear_external_pose_pointer(u8 k);
void animate_z_rotation_child_using_split_curve_and_time_tables_candidate(TurnTask *t);
void bind_model_slot_to_external_pose_and_copy_current_pose(u8 k, Mat44 *m);

typedef struct {
    u8 unk0[0xB20];
    Mat44 pose[1];
} PoseTab;

/* Plays the sounds of six motions of a related actor as their listed frames pass. */
void request_related_actor_animation_crossing_sounds_for_six_motion_ids_candidate(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x6E:
        if (D_0048BF60.unk18 & 1) {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 0, 0, speed);
        } else {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 1, 0, speed);
        }
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xC, t, 0, 1, speed);
        break;
    case 0x70:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 2, 0, speed);
        break;
    case 0xC8:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x52, t, 3, 2, speed);
        break;
    case 0x12E:
    case 0x12F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 8, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 7, 0, speed);
        break;
    case 0x132:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 8, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 7, 0, speed);
        break;
    }
}

void animate_z_rotation_child_using_split_curve_and_time_tables_candidate(TurnTask *t) {
    s8 j;
    u8 *r;
    SwitchKey *k;
    SwitchKey *e;
    f32 f;
    Mat44 m;

    r = D_00470090;
    switch (t->state) {
    case 0:
        t->state++;
        t->frame = 0;
        t->key = 0;
        t->mtx = *(Mat44 *)((u32)(t->model << 6) + (u32)r + 0xB20);
        bind_model_slot_to_external_pose_and_copy_current_pose(t->model, &t->mtx);
        break;
    case 1:
        for (j = 0; j < D_00306590.unkC + 1; j++) {
            if (t->go != 1) {
                continue;
            }
            k = D_0023AB00 + t->key;
            f = (k[1].v - k[0].v) * (f32)(t->frame - k[0].t) / (f32)(k[1].t - k[0].t);
            e = D_0023AB04 + t->key;
            f += k[0].v;
            t->frame++;
            if (e[1].t <= t->frame) {
                t->key++;
                e++;
            }
            if (e[1].t < 0) {
                t->go = 0;
                t->state = 0;
            }
            func_00340310(0, flConvertRtoS(f) & 0xFFFF, 0, &m);
            flmatInit((f32 *)&t->mtx);
            flmatMul33((f32 *)&t->mtx, (f32 *)RPART(t->model), (f32 *)&m);
            t->mtx.m[3][0] = RPART(t->model)->m[3][0];
            t->mtx.m[3][1] = RPART(t->model)->m[3][1];
            t->mtx.m[3][2] = RPART(t->model)->m[3][2];
            t->mtx.m[3][3] = RPART(t->model)->m[3][3];
        }
        break;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(t->model);
        ((PoseTab *)((u32)(t->model << 6) + (u32)r))->pose[0] = t->mtx;
        func_005436F0(t);
        break;
    }
}

/* Requests the sounds and effects of the actor's motions as their listed frames pass. */
void dispatch_actor_key_1f2_frame_crossing_sound_and_collision_schedules_candidate(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x66:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 0x15, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 0x15, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0x15, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x38, t, 0x15, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 0x14, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x66, t, 0x17, 0, speed);
        break;
    case 0xC8:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0, 0, speed);
        break;
    case 0xC9:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x60, t, 0, 0, speed);
        break;
    case 0xCA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, t, 1, 0, speed);
        break;
    case 0xCB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 0, speed);
        break;
    case 0x12C:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 9, 0, speed);
        break;
    case 0x12D:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 2, 0, speed);
        break;
    case 0x12E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 8, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 0xA, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x2E, t, 0, 0x67, speed);
        break;
    case 0x12F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 2, 0, speed);
        break;
    case 0x136:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 0xA, 0, speed);
        if (t->act[0] == 7) {
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x18, t, 0, 0x86, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x1A, t, 2, 0, speed);
        } else {
            crossing_gated_collision_flag_and_descriptor_update_candidate(6, t, 0, 0x63, speed);
        }
        break;
    case 0x137:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0x12, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x16, t, 0, 0x66, speed);
        break;
    case 0x138:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x9C, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xAE, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC4, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xD6, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0x13, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x9C, t, 0, 0x65, speed);
        break;
    case 0x139:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, t, 0, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0x64, speed);
        break;
    case 0x13A:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x1A, t, 0, 0x7F, speed);
        break;
    case 0x190:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 6, 0, speed);
        if (t->act[0] == 7) {
            crossing_gated_actor_action_from_saved_abb_byte_candidate(0x28, t, speed);
        }
        break;
    case 0x191:
    case 0x192:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 6, 0, speed);
        break;
    case 0x193:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 6, 0, speed);
        break;
    case 0x194:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 0, 0, speed);
        break;
    case 0x195:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 0, 0, speed);
        break;
    case 0x196:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, t, 4, 0, speed);
        break;
    case 0x197:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 4, 0, speed);
        break;
    case 0x19A:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, t, 5, 0, speed);
        break;
    case 0x19C:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x78, t, 4, 0, speed);
        break;
    case 0x19D:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x82, t, 4, 0, speed);
        break;
    }
}
#ifndef VERSION_F2 /* File 2 has its own copy of this function */

/* Plays the sounds of the 61c3e0 actor's secondary motions as their listed frames pass. */
void dispatch_actor_61c3e0_secondary_motion_sound_crossings_candidate(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x6E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0, 2, speed);
        break;
    case 0x6F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0, 2, speed);
        break;
    case 0xC8:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 8, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0xA, 0, speed);
        break;
    case 0xCA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4E, t, 0xB, 4, speed);
        break;
    case 0xCB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 2, 2, speed);
        break;
    case 0x130:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 7, 2, speed);
        break;
    case 0x132:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 7, 2, speed);
        break;
    case 0x133:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 5, 2, speed);
        break;
    case 0x134:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 4, 2, speed);
        break;
    case 0x135:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 4, 2, speed);
        break;
    case 0x136:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 5, 2, speed);
        break;
    }
}
#endif
#ifndef VERSION_F2 /* File 2 has its own copy of this function */

/* Plays the sounds of fourteen primary motions as their listed frames pass. */
void request_sound_crossings_for_fourteen_primary_clip_ids_candidate(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x69:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 8, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 8, 0, speed);
        break;
    case 0x96:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x21, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3E, t, 1, 0, speed);
        break;
    case 0x97:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x26, t, 2, 0, speed);
        break;
    case 0xFA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 0, 0, speed);
        break;
    case 0xFB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 0, 0, speed);
        break;
    case 0xFC:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0, 0, speed);
        break;
    case 0xFD:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x26, t, 1, 0, speed);
        break;
    case 0x12C:
    case 0x12D:
    case 0x12E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 6, 0, speed);
        break;
    case 0x130:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 4, 0, speed);
        break;
    case 0x132:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x26, t, 0, 0, speed);
        break;
    case 0x15E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 0xC, 0, speed);
        break;
    case 0x15F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 1, 0, speed);
        break;
    }
}
#endif

/* Plays the sounds of thirty-seven motions of the actor as their listed frames pass, and spatial sound 0x11 every 30
   frames. */
void dispatch_thirty_seven_motion_audio_schedules_and_periodic_event11_candidate(Thing *t, f32 speed) {
    if (D_0023BBA4 % 30 == 0) {
        request_spatial_actor_sound_bank12(t, 0x11, 0);
    }

    switch ((u16)t->layers[0].frame) {
    case 0x64:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0x13, 6, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA8, t, 0x13, 6, speed);
        break;
    case 0x65:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 0x13, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x78, t, 0x13, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xC, t, 3, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xCC, t, 3, speed);
        break;
    case 0x78:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x70, t, 0x13, 6, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xFA, t, 0x13, 6, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1AE, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x50, t, 3, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x84, t, 3, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xBE, t, 3, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x106, t, 3, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x15A, t, 3, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x1B0, t, 3, speed);
        break;
    case 0x79:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0x13, 6, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x48, t, 0x13, 6, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xAC, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x22, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x3E, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x54, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x76, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x92, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xB4, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xCE, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xEC, t, 1, speed);
        break;
    case 0x7A:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 0x13, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x20, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x4A, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x60, t, 1, speed);
        break;
    case 0x7B:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x50, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x7A, t, 0, speed);
        break;
    case 0x7C:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0x13, 6, speed);
        break;
    case 0x7D:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x18, t, 3, speed);
        break;
    case 0x7E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x3C, t, 3, speed);
        break;
    case 0x7F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x18, t, 0, speed);
        break;
    case 0x80:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x38, t, 8, 0, speed);
        break;
    case 0x81:
        crossing_gated_surface_audio_and_bank_one_variant_candidate(8, t, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0x13, 6, speed);
        break;
    case 0x82:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x18, t, 3, speed);
        break;
    case 0x83:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x18, t, 3, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xD8, t, 3, speed);
        break;
    case 0xC8:
    case 0xC9:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0xB, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x2C, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x4C, t, 0, speed);
        break;
    case 0xCA:
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xC, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x14, t, 0, speed);
        break;
    case 0xCB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x1C, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x36, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x4A, t, 0, speed);
        break;
    case 0xCC:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 0xD, 0, speed);
        break;
    case 0xCD:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0xD, 0, speed);
        break;
    case 0xCE:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 6, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x16, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x2E, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x4E, t, 0, speed);
        break;
    case 0xCF:
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x16, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x20, t, 0, speed);
        break;
    case 0xD0:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 0xD, 0, speed);
        break;
    case 0xD1:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0xD, 0, speed);
        break;
    case 0xD2:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 6, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x40, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x5A, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x78, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xD0, t, 0, speed);
        break;
    case 0x12C:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 5, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4E, t, 0x13, 6, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x90, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x7E, t, 3, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x9C, t, 3, speed);
        break;
    case 0x12D:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 5, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4C, t, 0x13, 6, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x8C, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x46, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x60, t, 0, speed);
        break;
    case 0x12E:
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xC, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x20, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x46, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x74, t, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x86, t, 0x13, 6, speed);
        break;
    case 0x12F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x24, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x3A, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x6C, t, 0, speed);
        break;
    case 0x130:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x1C, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x36, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x4E, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x80, t, 2, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x86, t, 2, speed);
        break;
    case 0x131:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x19, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x18, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x2E, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x6A, t, 4, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x84, t, 2, speed);
        break;
    case 0x132:
    case 0x133:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x74, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x22, t, 4, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x50, t, 2, speed);
        break;
    case 0x134:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0x12, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x44, t, 0x12, 0, speed);
        break;
    case 0x135:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0x12, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x52, t, 0x12, 0, speed);
        break;
    case 0x136:
    case 0x137:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 5, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4A, t, 0x13, 6, speed);
        break;
    }
}

/* Requests the sounds of motion 0x66: one when it starts and one at its frame 12. */
void dispatch_motion66_audio_with_520_duplicate_marker_candidate(Thing *t, f32 speed) {
    u16 motion = t->layers[0].frame;

    switch (motion) {
    case 0x66:
        if (t->unk520 != motion) {
            t->unk520 = motion;
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 2, 3, speed);
        }
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 0, 2, speed);
        break;
    }
}

/* Plays the sounds of an actor motion list as their listed frames pass; motion 0x134 depends on its health. */
void func_006999A0(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0xA0:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x26, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x38, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x48, t, 0, 2, speed);
        break;
    case 0xA1:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0, 2, speed);
        break;
    case 0xA2:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 2, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 2, 0, speed);
        break;
    case 0xA3:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 2, 0, speed);
        break;
    case 0xC8:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x54, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x64, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x74, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x7C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6C, t, 0, 2, speed);
        break;
    case 0xFA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 2, speed);
        break;
    case 0xFB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x42, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x52, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 3, 0, speed);
        break;
    case 0xFC:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0, 2, speed);
        break;
    case 0x12C:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x26, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, t, 0, 2, speed);
        break;
    case 0x12E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0, 2, speed);
        break;
    case 0x12F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 4, 0, speed);
        break;
    case 0x131:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 2, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 0, 2, speed);
        break;
    case 0x132:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 9, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 5, 0, speed);
        break;
    case 0x133:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0, 2, speed);
        break;
    case 0x134:
        if (t->hp > 0) {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 6, 0, speed);
        } else {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 7, 0, speed);
        }
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0, 2, speed);
        break;
    }
}

/* Plays the sounds, surface effects and events of the 6ce actor's motions as their listed frames pass. */
void dispatch_actor_6ce_motion_sound_surface_and_event_crossings_candidate(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x64:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x76, t, 0, 2, speed);
        break;
    case 0x6F:
    case 0x70:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 0, 2, speed);
        break;
    case 0xC8:
        crossing_gated_collision_flag_and_descriptor_update_candidate(0xE, t, 0, 0x54, speed);
        break;
    case 0xC9:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 3, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x54, t, 4, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x58, t, 0xB, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6A, t, 2, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x78, t, 4, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xAA, t, 4, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xD8, t, 0xB, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x60, t, 0, 0x55, speed);
        Actor_SpawnFloorSplashOnFrame(0x6E, t, 3, 0, 4, speed);
        Actor_SpawnFloorSplashOnFrame(0x8C, t, 3, 0, 4, speed);
        Actor_SpawnFloorSplashOnFrame(0xB4, t, 3, 0, 4, speed);
        break;
    case 0xD2:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 3, 0, speed);
        Actor_SpawnFloorSplashOnFrame(0, t, 2, 0, 0xE, speed);
        break;
    case 0xD3:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 3, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 4, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, t, 0xB, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x52, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5C, t, 0, 2, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x3E, t, 0, 0x6B, speed);
        break;
    case 0xD4:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 3, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4C, t, 9, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6E, t, 9, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x90, t, 0xB, 0, speed);
        Actor_SpawnFloorSplashOnFrame(0x1E, t, 2, 0, 0xE, speed);
        Actor_SpawnFloorSplashOnFrame(0x3C, t, 2, 0, 0xE, speed);
        Actor_SpawnFloorSplashOnFrame(0x96, t, 2, 0, 0xE, speed);
        break;
    case 0xD5:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 3, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0xB, 0, speed);
        break;
    case 0xD6:
        Actor_SpawnFloorSplashOnFrame(0x1E, t, 2, 0, 0xE, speed);
        Actor_SpawnFloorSplashOnFrame(0x5A, t, 2, 0, 0xE, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x58, t, 0, 0x6B, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 3, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, t, 4, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5E, t, 0xB, 0, speed);
        break;
    case 0x12C:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 6, 0, speed);
        break;
    case 0x12D:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 6, 0, speed);
        break;
    case 0x12E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 6, 0, speed);
        break;
    case 0x136:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0xB, 0, speed);
        Actor_SpawnFloorSplashOnFrame(4, t, 2, 0, 0xE, speed);
        Actor_SpawnFloorSplashOnFrame(6, t, 2, 0, 4, speed);
        Actor_SpawnFloorSplashOnFrame(0x1E, t, 2, 0, 3, speed);
        Actor_SpawnFloorSplashOnFrame(0x1E, t, 2, 0, 4, speed);
        Actor_SpawnFloorSplashOnFrame(0x1E, t, 2, 0, 0x1A, speed);
        Actor_SpawnFloorSplashOnFrame(0x3C, t, 1, 0, 3, speed);
        Actor_SpawnFloorSplashOnFrame(0x3C, t, 1, 0, 4, speed);
        Actor_SpawnFloorSplashOnFrame(0x3C, t, 1, 0, 0x1A, speed);
        break;
    }
}
#ifndef VERSION_F2 /* File 2 has its own copy of this function */

/* Plays the sounds of the 6d actor's primary motions as their listed frames pass. */
void dispatch_actor_6d_motion_primary_track_sound_crossings_candidate(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x64:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 0xB, 0, speed);
        break;
    case 0xC8:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 0, 2, speed);
        break;
    case 0xC9:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 0, 2, speed);
        break;
    case 0xCA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x46, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x52, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x78, t, 0, 2, speed);
        break;
    case 0xCD:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 2, 0, speed);
        break;
    case 0xCE:
    case 0xCF:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 2, speed);
        break;
    case 0x12C:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 5, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2A, t, 0, 2, speed);
        break;
    case 0x12D:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x7E, t, 3, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x98, t, 2, 0, speed);
        break;
    case 0x12E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2A, t, 5, 0, speed);
        break;
    case 0x12F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 3, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 2, 0, speed);
        break;
    case 0x191:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3E, t, 4, 0, speed);
        break;
    case 0x192:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 4, 0, speed);
        break;
    case 0x193:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 2, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x44, t, 0, 2, speed);
        break;
    case 0x194:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, t, 2, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0, 2, speed);
        break;
    case 0x195:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x60, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x76, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB2, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC0, t, 4, 0, speed);
        break;
    case 0x196:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0xB, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 0xB, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 0xB, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x38, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x38, t, 0xB, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4C, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4C, t, 0xB, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5E, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5E, t, 0xB, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6E, t, 0xA, 0, speed);
        break;
    case 0x199:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 4, 0, speed);
        break;
    }
}
#endif

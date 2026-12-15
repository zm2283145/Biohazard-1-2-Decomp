/* BOTH GAMES | game > enemies > regis licker > regis_licker_4.c */
/* Regis Licker (type 20). */

#include "common.h"
#include "object.h"
#include "thing.h"

/* A character's motion layer (0x20 bytes from 0x1E4). */
typedef struct {
    f32 start;          /* 0x00: the frame it started on */
    f32 unk4;           /* 0x04: the motion's length */
    f32 unk8;           /* 0x08 */
    s8 unkC;            /* 0x0C */
    s8 flags;           /* 0x0D: 0x8 blending in, 0x10 (the blend time was negative) */
    s16 motion;         /* 0x0E */
    f32 blendStep;      /* 0x10 */
    f32 blendPos;       /* 0x14: 0 to 1 */
    u16 blendFrames;    /* 0x18 */
    u8 unk1A[6];
} ObjLayer;

typedef struct {
    f32 x, y, z;
} Vec3f;

/* The model's root bone: 0x70 its motion this frame. */
typedef struct {
    u8 unk0[0x70];
    Vec3f delta;        /* 0x70 */
} AnimRoot;

/* What a character's model animates with: the animation and its root bone. */
typedef struct {
    void *anim;
    AnimRoot *root;     /* 0x4 */
} ObjAnim;

extern u8 D_0023BF7C;

void select_related_actor_motion_or_tick_when_already_selected_candidate(Thing *t, s32 motion, f32 start);
void choose_related_actor_followup_from_counter_and_target_geometry_candidate(Thing *t);
s16 S16_ClampAbs(s16 v, s16 lim);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void activate_actor_animation_track_banks(DrawObjFull *o);
void consume_model_root_translation_delta(DrawObjFull *o, ObjAnim *a);
void blend_actor_primary_and_secondary_channel_nodes_candidate(DrawObjFull *o, u16 layer, f32 w, f32 inv);
void dispatch_actor_category_cleanup_candidate(DrawObjFull *o, f32 speed);
s32 advance_actor_animation_track_and_extract_motion_candidate(DrawObjFull *o, u16 layer, f32 speed);
s8 advance_and_evaluate_actor_animation_channel_in_bank_candidate(DrawObjFull *o, u16 layer, f32 speed, s32 which);

/* Turns towards its target, 273 angle units a frame, until it nearly faces it, then picks what to do next. */
void turn_to_heading(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unkBD8 < 0) {
            select_related_actor_motion_or_tick_when_already_selected_candidate(t, 1, 0.0f);
        } else {
            select_related_actor_motion_or_tick_when_already_selected_candidate(t, 2, 0.0f);
        }
        activate_actor_animation_track_banks((DrawObjFull *)t);
        t->unk9A = D_0023BF7C * 273;
        break;
    case 1:
        if (t->unkBD8 < 0x800 && t->unkBD8 > -0x800) {
            choose_related_actor_followup_from_counter_and_target_geometry_candidate(t);
        } else {
            t->rot[1] += S16_ClampAbs(t->unkBD8, t->unk9A);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* A frame of o's motion with two layers at speed: both layers advance, layer 0 is mixed in by its blend position and
   the model's root movement is used up. Returns layer 0's result. */
u8 tick_related_actor_blended_motion_and_consume_root_delta_candidate_00580E50(DrawObjFull *o, f32 speed) {
    u8 r;

    dispatch_actor_category_cleanup_candidate(o, speed);
    advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 0, speed, 1);
    advance_actor_animation_track_and_extract_motion_candidate(o, 1, speed);
    r = advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 0, speed, 0);
    blend_actor_primary_and_secondary_channel_nodes_candidate(o, 0, ((ObjLayer *)&o->unk1E4)->blendPos,
                                                         1.0f - ((ObjLayer *)&o->unk1E4)->blendPos);
    consume_model_root_translation_delta(o, *(ObjAnim **)o->model);
    return r;
}

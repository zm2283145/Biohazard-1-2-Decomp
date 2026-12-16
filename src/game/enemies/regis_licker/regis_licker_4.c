/* BOTH GAMES | game > enemies > regis licker > regis_licker_4.c */
/* Regis Licker (type 20). */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "regis_licker.h"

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

void select_related_actor_motion_or_tick_when_already_selected_candidate(Thing *t, s32 motion, f32 start);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void activate_actor_animation_track_banks(DrawObjFull *o);
void consume_model_root_translation_delta(DrawObjFull *o, ObjAnim *a);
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
            RegisLicker_ChooseNextAction(t);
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
    blend_actor_primary_and_secondary_channel_nodes_candidate(o, 0, ((RegisTrack *)&o->unk1E4)->blendPos,
                                                         1.0f - ((RegisTrack *)&o->unk1E4)->blendPos);
    consume_model_root_translation_delta(o, *(ObjAnim **)o->model);
    return r;
}

#ifdef VERSION_F1
/* Checks whether a target below the Regis Licker is within 100 units and starts the tongue snare (action 2, step 1). */
s32 RegisLicker_TryCloseSnare(Thing *t) {
    DrawObjFull *target = t->target;
    s32 i;

    if (t->hp <= 0) {
        return 0;
    }
    if (target == NULL) {
        return 0;
    }
    if (t->pos[1] < target->unk38[1]) {
        return 0;
    }
    if (t->act[0] == 1 && t->act[1] == 2) {
        return 0;
    }
    if (t->act[0] == 1 || t->act[0] == 3 || (t->act[0] == 2 && t->act[1] == 0)) {
        f32 tongueY = ((RegisBones *)t->model)->headBone->world[3][1];

        for (i = 0; i < 4; i++) {
            if (!(D_00476DD0[t->unkBB6[i]].unk38[1] <= tongueY)) {
                t->unkBB6[i] = 0;
            }
        }
        func_00604750(t, t->sightRange, t->unkC8C, t->unkBD0, 0xE);
        Thing_PickTarget(t, 250);
        if (test_and_apply_related_actor_interaction_admission_candidate(t, target, 0x10000, 0xE, 100.0f) != 0) {
            set_related_actor_action_and_initialize_transition_candidate(t, 2, 1);
            t->contactFlags |= 1;
            tick_actor_animation_tracks_candidate(t, 1.0f);
            return 1;
        }
    }
    return 0;
}
#endif

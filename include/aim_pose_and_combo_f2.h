#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > aim_pose_and_combo_f2.h */
#ifndef AIM_POSE_AND_COMBO_F2_H
#define AIM_POSE_AND_COMBO_F2_H

#include "common.h"
#include "vu0.h"
#include "effect.h"

/* A model, as far as its motion data. */
typedef struct {
    void **blocks;
} ModelMotionData;

void Actor_RunMotionEvents(DrawObjFull *o, f32 speed);
s8 Actor_AdvanceTrackAndEvaluate(DrawObjFull *, u16, f32, s32);
void Actor_BlendTracks(DrawObjFull *o, u16 layer, f32 w, f32 inv);
void consume_model_root_translation_delta();
s32 blend_layer_motion(void *, s32, f32);

u8 Char_StepDirectionalPose(DrawObjFull *o, f32 speed);

#endif
#else
/* FILE 2 ONLY | include > aim_pose_and_combo_f2.h */
#ifndef AIM_POSE_AND_COMBO_F2_H
#define AIM_POSE_AND_COMBO_F2_H

#include "common.h"
#include "vu0.h"
#include "effect.h"

/* A model, as far as its motion data. */
typedef struct {
    void **blocks;
} ModelMotionData;

void dispatch_actor_category_cleanup_candidate(DrawObjFull *o, f32 speed);
s8 advance_and_evaluate_actor_animation_channel_in_bank_candidate(DrawObjFull *, u16, f32, s32);
void blend_actor_primary_and_secondary_channel_nodes_candidate(DrawObjFull *o, u16 layer, f32 w, f32 inv);
void consume_model_root_translation_delta();
s32 blend_layer_motion(void *, s32, f32);

u8 Char_StepDirectionalPose(DrawObjFull *o, f32 speed);

#endif
#endif

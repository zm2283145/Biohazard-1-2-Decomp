#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > step_to_door_spot.h */
#ifndef STEP_TO_DOOR_SPOT_H
#define STEP_TO_DOOR_SPOT_H

#include "common.h"
#include "motion_ref.h"
#include "object.h"
#include "vu0.h"

s32 Char_SlideToDoorSpot(DrawObjFull *o);
s16 Char_GetTurnSpeed(DrawObjFull *o);
MotRef *Char_GetMotionRef(DrawObjFull *o, s32 id);
void Char_UnpackMotionRef(DrawObjFull *o, MotInfo *info, MotRef *m);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
s32 advance_four_animation_bank_channels_then_blend_and_publish_class_zero_motion_flags_candidate(DrawObjFull *o, f32 speed, f32 w);
s32 advance_actor_animation_track_and_extract_motion_candidate(DrawObjFull *o, u16 layer, f32 speed);
s8 advance_and_evaluate_actor_animation_channel_in_bank_candidate(DrawObjFull *o, u16 layer, f32 speed, s32 which);
void blend_actor_primary_and_secondary_channel_nodes_candidate(DrawObjFull *o, u16 layer, f32 w, f32 inv);
void dispatch_actor_category_cleanup_candidate(DrawObjFull *o, f32 speed);
f32 plFCVFcurveInterpolateHermite(f32 t, f32 p0, f32 t0, f32 m0, f32 p1, f32 t1, f32 m1);
f32 Math_SafeSqrt(f32 x);
/* match: its motion ids are s16 where it is defined; here they are passed on as unsigned. */
void start_motion_with_second_motion(DrawObjFull *o, u16 id, u16 id2, f32 w);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);

#endif

#else
/* BOTH GAMES | include > step_to_door_spot.h */
#ifndef STEP_TO_DOOR_SPOT_H
#define STEP_TO_DOOR_SPOT_H

#include "common.h"
#include "motion_ref.h"
typedef struct {
    s8 set;
    u8 unk1;
    s8 unk2;
    s8 unk3;
    s8 unk4;
    u8 unk5;
    u8 unk6;
    u8 pad7;
    s16 frame1;
    s16 frame0;
} MotInfo;

#include "motion_ref.h"
#include "object.h"
#include "vu0.h"

s32 Char_SlideToDoorSpot(DrawObjFull *o);
s16 Char_GetTurnSpeed(DrawObjFull *o);
MotRef *Char_GetMotionRef(DrawObjFull *o, s32 id);
void Char_UnpackMotionRef(DrawObjFull *o, MotInfo *info, MotRef *m);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
s32 advance_four_animation_bank_channels_then_blend_and_publish_class_zero_motion_flags_candidate(DrawObjFull *o, f32 speed, f32 w);
s32 advance_actor_animation_track_and_extract_motion_candidate(DrawObjFull *o, u16 layer, f32 speed);
s8 advance_and_evaluate_actor_animation_channel_in_bank_candidate(DrawObjFull *o, u16 layer, f32 speed, s32 which);
void blend_actor_primary_and_secondary_channel_nodes_candidate(DrawObjFull *o, u16 layer, f32 w, f32 inv);
void dispatch_actor_category_cleanup_candidate(DrawObjFull *o, f32 speed);
f32 plFCVFcurveInterpolateHermite(f32 t, f32 p0, f32 t0, f32 m0, f32 p1, f32 t1, f32 m1);
f32 Math_SafeSqrt(f32 x);
/* match: its motion ids are s16 where it is defined; here they are passed on as unsigned. */
void select_primary_motion_and_secondary_motion_id_then_blend_both_channels_candidate(DrawObjFull *o, u16 id, u16 id2, f32 w);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);

#endif

#endif

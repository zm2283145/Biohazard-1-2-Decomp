#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > game_player_motion_events_decls.h */
#ifndef GAME_PLAYER_MOTION_EVENTS_DECLS_H
#define GAME_PLAYER_MOTION_EVENTS_DECLS_H

#include "common.h"
#include "motionm.h"

void MotEvent_RunEighteenPairedMotions(MotionActor *t, f32 speed);
void start_effect_for_motion_3_or_0x35(DrawObjFull *o, f32 speed);
void create_class_two_actor_callback(s32 frame, DrawObjFull *o, f32 speed);
void MotionEvents_Dispatch(DrawObjFull *o, f32 speed);
void request_bank13_sound_on_frame(s32 frame, DrawObjFull *o, s32 n, s32 base,
    f32 speed);
void motion_event_callback_5a0920_no_op(void);
void motion_event_callback_5a0990_no_op(void);
void motion_event_callback_5a09a0_no_op(void);
void motion_event_callback_5a09b0_no_op(void);
void motion_event_callback_5a09c0_no_op(void);
void motion_event_callback_5a09e0_no_op(void);
void motion_event_callback_5a09f0_no_op(void);
void motion_event_callback_5a0a00_no_op(void);
void motion_event_callback_5a0a10_no_op(void);
void motion_event_callback_5a0b30_no_op(void);
void motion_event_callback_5a0b40_no_op(void);
void motion_event_callback_5a0b50_no_op(void);
void motion_event_callback_5a0b60_no_op(void);
void motion_event_callback_5a0b70_no_op(void);
void motion_event_callback_5a0b80_no_op(void);
void motion_event_callback_5a0b90_no_op(void);
void scenario_one_motion640_position_audio34(DrawObjFull *o, f32 speed);

#endif
#endif

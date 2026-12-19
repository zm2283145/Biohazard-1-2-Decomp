/* FILE 2 ONLY | game > player > motion events > motion_events_3_f2.c */
/* Sounds, attacks and effects that go with each character motion. */

#include "common.h"
#include "motionm.h"
#include "object.h"
#include "gamedecl.h"
#include "actor_f2.h"
#include "effect.h"
#include "job.h"
#include "thing.h"
#include "game.h"
#include "options.h"

void func_00576B10(void);
void MotionEvents_005764C0(MotionActor *t, f32 speed);
void MotionEvents_00576BA0(MotionActor *t, f32 speed);
void MotionEvents_00576FC0(MotionActor *t, f32 speed);
void MotionEvents_005775B0(MotionActor *t, f32 speed);
void MotionEvents_005777D0(MotionActor *t, f32 speed);
void MotionEvents_00577C20(MotionActor *t, f32 speed);
void MotionEvents_00578280(MotionActor *t, f32 speed);
void MotionEvents_005783B0(MotionActor *t, f32 speed);
void MotionEvents_00578530(MotionActor *t, f32 speed);
 void dispatch_five_paired_motion_node15(MotionActor *t, f32 speed);
 void dispatch_four_paired_motion_node14(MotionActor *t, f32 speed);
 void dispatch_six_paired_motion_node_audio(MotionActor *t, f32 speed);
 void dispatch_three_paired_motion_node(MotionActor *t, f32 speed);
 void func_00576470(MotionActor *t);
 void func_00576B20(MotionActor *t, f32 speed);
 void func_00576F70(MotionActor *t);
 void func_005772D0(MotionActor *t);
 void func_005774F0(MotionActor *t, f32 x);
 void func_00577AE0(MotionActor *t);
 void func_00578840(MotionActor *t, f32 x);
 void func_00578900(MotionActor *t, f32 x);

s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
void request_class1_actor_sound_bank13(DrawObjFull *o, s32 se);
void motion_event_callback_5a0920_no_op(MotionActor *t, f32 speed);
void scenario_one_motion640_position_audio34(MotionActor *t, f32 speed);
void motion_event_callback_5a0990_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a09a0_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a09b0_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a09c0_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a09d0_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a09e0_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a09f0_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0a00_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0a10_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0a20_no_op(MotionActor *t, f32 speed);
void Char_PlayMotion64A64BFootsteps(MotionActor *t, f32 speed);
void motion_event_callback_5a0b30_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0b40_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0b50_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0b60_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0b70_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0b80_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0b90_no_op(MotionActor *t, f32 speed);

/* Motion events of a character on another character's motion set: runs the handler of that set (byte 0xCE9).
   File 2 only. */
void dispatch_extended_actor_ce_effect_sparse_types_to_fifteen_handlers(MotionActor *t, f32 speed) {
    switch (t->unkCE9) {
    case 0:
        func_00576470(t);
        break;
    case 1:
        MotionEvents_005764C0(t, speed);
        break;
    case 2:
        dispatch_three_paired_motion_node(t, speed);
        break;
    case 5:
        func_00576B10();
        break;
    case 0xC:
        func_00576B20(t, speed);
        break;
    case 0x10:
        MotionEvents_00576BA0(t, speed);
        break;
    case 0x12:
        dispatch_five_paired_motion_node15(t, speed);
        break;
    case 0x14:
        func_00576F70(t);
        break;
    case 0x16:
        MotionEvents_00576FC0(t, speed);
        break;
    case 0x1A:
        func_005772D0(t);
        break;
    case 0x1B:
        dispatch_six_paired_motion_node_audio(t, speed);
        break;
    case 0x1D:
        func_005774F0(t, speed);
        break;
    case 0x20:
        MotionEvents_005775B0(t, speed);
        break;
    case 0x21:
        MotionEvents_005777D0(t, speed);
        break;
    case 0x23:
        func_00577AE0(t);
        break;
    case 0x24:
        dispatch_four_paired_motion_node14(t, speed);
        break;
    case 0x29:
        MotionEvents_00577C20(t, speed);
        break;
    case 0x2B:
        MotionEvents_00578280(t, speed);
        break;
    case 0x2C:
        MotionEvents_005783B0(t, speed);
        break;
    case 0x2D:
        MotionEvents_00578530(t, speed);
        break;
    case 0x3F:
        func_00578840(t, speed);
        break;
    case 0x40:
        func_00578900(t, speed);
        break;
    }
}

/* Plays sound `base`, or one of the n from it, when the motion crosses `frame`.
   File 2 only. */
void func_0056AD50(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(o, 1, frame, speed)) {
        if (n != 0) {
            request_class1_actor_sound_bank13(o, (u16)base + (u16)random_number(1) % (u16)n);
        } else {
            request_class1_actor_sound_bank13(o, (u16)base);
        }
    }
}

/* Empty function.
   File 2 only. */
void func_00576B10(void) {
}

/* Motion events of the current room: runs its callback, which is empty for most rooms.
   File 2 only. */
void MotionEvents_00570310(MotionActor *t, f32 speed) {
    switch (gOptions.scenario) {
    case 0:
        motion_event_callback_5a0920_no_op(t, speed);
        break;
    case 1:
        scenario_one_motion640_position_audio34(t, speed);
        break;
    case 2:
        motion_event_callback_5a0990_no_op(t, speed);
        break;
    case 4:
        motion_event_callback_5a09a0_no_op(t, speed);
        break;
    case 6:
        motion_event_callback_5a09b0_no_op(t, speed);
        break;
    case 10:
        motion_event_callback_5a09c0_no_op(t, speed);
        break;
    case 15:
        motion_event_callback_5a09d0_no_op(t, speed);
        break;
    case 16:
        motion_event_callback_5a09e0_no_op(t, speed);
        break;
    case 18:
        motion_event_callback_5a09f0_no_op(t, speed);
        break;
    case 19:
        motion_event_callback_5a0a00_no_op(t, speed);
        break;
    case 24:
        motion_event_callback_5a0a10_no_op(t, speed);
        break;
    case 26:
        motion_event_callback_5a0a20_no_op(t, speed);
        break;
    case 28:
        Char_PlayMotion64A64BFootsteps(t, speed);
        break;
    case 32:
        motion_event_callback_5a0b30_no_op(t, speed);
        break;
    case 34:
        motion_event_callback_5a0b40_no_op(t, speed);
        break;
    case 35:
        motion_event_callback_5a0b50_no_op(t, speed);
        break;
    case 37:
        motion_event_callback_5a0b60_no_op(t, speed);
        break;
    case 39:
        motion_event_callback_5a0b70_no_op(t, speed);
        break;
    case 40:
        motion_event_callback_5a0b80_no_op(t, speed);
        break;
    case 41:
        motion_event_callback_5a0b90_no_op(t, speed);
        break;
    }
}

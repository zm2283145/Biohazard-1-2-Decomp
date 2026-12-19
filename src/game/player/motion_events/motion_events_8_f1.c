/* FILE 1 ONLY | game > player > motion events > motion_events_8_f1.c */
/* File 1 game overlay: the motion events of one enemy. File 2's matched code, with File 1's offsets and ids. */
#include "options.h"
#include "motionm.h"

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

/* Runs the motion event callback of the current room (most rooms have an empty one); every callback takes the actor and its frame speed.
   File 1 only. */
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

// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > player > motion events > motion_events_set2_f2.c */
/* File 2's build of the motion events of the motion set 2 for layer 1 (unk212): footsteps, sounds and effects of the
   motions 0x65 to 0x68 and 0x12C. File 1's is in player/motion_events/motion_set7_events_f1.c. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "vu0.h"
#include "gamedecl.h"

void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void MotEvent_Sound(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);
void Actor_SoundAtFrame(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);

/* Plays the footsteps, sounds and effects of the motions 0x65 to 0x68 and 0x12C at their frames.
   File 2 only. */
void MotionEvents_Set7(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        Actor_SoundAtFrame(46, o, 0, 0, speed);
        Actor_SoundAtFrame(86, o, 0, 0, speed);
        Actor_SoundAtFrame(126, o, 0, 0, speed);
        MotEvent_Effect(46, o, 6, 129, 0, speed);
        MotEvent_Effect(86, o, 6, 130, 0, speed);
        MotEvent_Effect(126, o, 6, 129, 0, speed);
        break;
    case 0x66:
        Actor_SoundAtFrame(22, o, 0, 0, speed);
        Actor_SoundAtFrame(78, o, 0, 0, speed);
        Actor_SoundAtFrame(132, o, 0, 0, speed);
        Actor_SoundAtFrame(180, o, 0, 0, speed);
        MotEvent_Effect(22, o, 6, 65, 0, speed);
        MotEvent_Effect(78, o, 6, 66, 0, speed);
        MotEvent_Effect(132, o, 6, 65, 0, speed);
        MotEvent_Effect(180, o, 6, 66, 0, speed);
        break;
    case 0x67:
        Actor_SoundAtFrame(28, o, 1, 0, speed);
        Actor_SoundAtFrame(52, o, 1, 0, speed);
        MotEvent_Sound(58, o, 2, 8, speed);
        MotEvent_Effect(28, o, 6, 129, 0, speed);
        MotEvent_Effect(52, o, 6, 130, 0, speed);
        break;
    case 0x68:
        Actor_SoundAtFrame(8, o, 0, 0, speed);
        Actor_SoundAtFrame(24, o, 0, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
        break;
    case 0x12C:
        MotEvent_Sound(14, o, 0, 16, speed);
        Actor_SoundAtFrame(12, o, 0, 0, speed);
        Actor_SoundAtFrame(38, o, 0, 0, speed);
        Actor_SoundAtFrame(48, o, 0, 0, speed);
        break;
    }
}

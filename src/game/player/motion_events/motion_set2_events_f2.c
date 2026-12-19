/* FILE 2 ONLY | game > player > motion events > motion_set2_events_f2.c */
/* The sounds and effects of motion set 2. */

#include "common.h"
#include "motionbank.h"
#include "actor_f2.h"
#include "effect.h"
#include "job.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "options.h"
#include "message.h"

/* Motion events of the characters' motion set 2: the footsteps, sounds, attacks and effects of layer 1's motion,
   then what func_0056AC10 plays for layer 0's (probably footsteps). The empty cases are kept so that the switch
   compiles to the original's jump table.
   File 2 only. */
void MotionEvents_Set2(BankMotionActor *t, f32 speed) {
    switch ((u16)t->layers[1].motion) {
    case 0x65:
        Actor_SoundAtFrame(0x1E, t, 0, 0, speed);
        Actor_SoundAtFrame(0x48, t, 0, 0, speed);
        Actor_SoundAtFrame(0x7C, t, 0, 0, speed);
        MotEvent_Effect(0x1E, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x48, t, 6, 0x82, 0, speed);
        MotEvent_Effect(0x7C, t, 6, 0x81, 0, speed);
        break;
    case 0x66:
        Actor_SoundAtFrame(0x1A, t, 0, 0, speed);
        Actor_SoundAtFrame(0x48, t, 0, 0, speed);
        Actor_SoundAtFrame(0x76, t, 0, 0, speed);
        Actor_SoundAtFrame(0xA2, t, 0, 0, speed);
        MotEvent_Effect(0x1A, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0x48, t, 6, 0x42, 0, speed);
        MotEvent_Effect(0x76, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0xA2, t, 6, 0x42, 0, speed);
        break;
    case 0x67:
        Actor_SoundAtFrame(0x1C, t, 1, 0, speed);
        Actor_SoundAtFrame(0x32, t, 1, 0, speed);
        MotEvent_Sound(0x3A, t, 2, 8, speed);
        MotEvent_Effect(0x1C, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x32, t, 6, 0x82, 0, speed);
        break;
    case 0x68:
        Actor_SoundAtFrame(8, t, 0, 0, speed);
        Actor_SoundAtFrame(0x12, t, 0, 0, speed);
        break;
    case 0x6B:
        break;
    case 0x122:
        break;
    case 0x123:
        break;
    case 0x124:
        break;
    case 0x173:
        break;
    case 0x175:
        break;
    case 0x176:
        break;
    case 0x177:
        break;
    case 0x178:
        break;
    case 0x179:
        break;
    case 0x12D:
        Actor_SoundAtFrame(0x34, t, 0, 0, speed);
        MotEvent_Sound(0x10, t, 2, 3, speed);
        MotEvent_Attack(0xE, t, 0, 0x78, speed);
        MotEvent_Attack(0x16, t, 3, 0, speed);
        break;
    case 0x12F:
        MotEvent_Sound(0x1E, t, 2, 3, speed);
        Actor_SoundAtFrame(0x2E, t, 0, 0, speed);
        MotEvent_Attack(0xA, t, 0, 0x83, speed);
        MotEvent_Attack(0x26, t, 3, 0, speed);
        MotEvent_Attack(0x28, t, 0, 0x84, speed);
        MotEvent_Attack(0x32, t, 3, 0, speed);
        break;
    case 0x130:
        Actor_SoundAtFrame(0x20, t, 0, 0, speed);
        break;
    case 0x172:
        Actor_SoundAtFrame(0x10, t, 0, 0, speed);
        break;
    case 0x174:
        Actor_SoundAtFrame(0x10, t, 0, 0, speed);
        break;
    }

    switch ((u16)t->layers[0].motion) {
    case 0x11F:
        func_0056AC10(0x1C, t, 0, 0, speed);
        func_0056AC10(0x4E, t, 0, 0, speed);
        break;
    case 0x120:
        func_0056AC10(0x1C, t, 0, 0, speed);
        func_0056AC10(0x4E, t, 0, 0, speed);
        break;
    case 0x121:
        func_0056AC10(0x24, t, 0, 0, speed);
        func_0056AC10(0x54, t, 0, 0, speed);
        break;
    case 0x122:
        func_0056AC10(0x38, t, 0, 0, speed);
        func_0056AC10(0x70, t, 0, 0, speed);
        break;
    case 0x17A:
        func_0056AC10(0xA, t, 0, 0, speed);
        break;
    case 0x17B:
        func_0056AC10(8, t, 0, 0, speed);
        break;
    }
}

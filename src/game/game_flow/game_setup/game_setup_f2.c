/* FILE 2 ONLY | game > game flow > game setup > game_setup_f2.c */
/* Starting a game, loading and releasing models, messages. */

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

void restore_channel_level_and_unpause(s32 n);
void stop_stream_channel_after_backend_noop(s32 n);

void *memset(void *p, s32 c, u32 n);
extern u8 D_00755BA0[0x80];

/* Motion events of the characters' motion set 2: the footsteps, sounds, attacks and effects of layer 1's motion,
   then the footsteps of layer 0's. */
void MotionEvents_005BB880(BankMotionActor *t, f32 speed) {
    switch ((u16)t->layers[1].frame) {
    case 0x65:
        func_0056AB70(0x1E, t, 0, 0, speed);
        func_0056AB70(0x48, t, 0, 0, speed);
        func_0056AB70(0x7C, t, 0, 0, speed);
        MotEvent_Effect(0x1E, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x48, t, 6, 0x82, 0, speed);
        MotEvent_Effect(0x7C, t, 6, 0x81, 0, speed);
        break;
    case 0x66:
        func_0056AB70(0x1A, t, 0, 0, speed);
        func_0056AB70(0x48, t, 0, 0, speed);
        func_0056AB70(0x76, t, 0, 0, speed);
        func_0056AB70(0xA2, t, 0, 0, speed);
        MotEvent_Effect(0x1A, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0x48, t, 6, 0x42, 0, speed);
        MotEvent_Effect(0x76, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0xA2, t, 6, 0x42, 0, speed);
        break;
    case 0x67:
        func_0056AB70(0x1C, t, 1, 0, speed);
        func_0056AB70(0x32, t, 1, 0, speed);
        MotEvent_Sound(0x3A, t, 2, 8, speed);
        MotEvent_Effect(0x1C, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x32, t, 6, 0x82, 0, speed);
        break;
    case 0x68:
        func_0056AB70(8, t, 0, 0, speed);
        func_0056AB70(0x12, t, 0, 0, speed);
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
        func_0056AB70(0x34, t, 0, 0, speed);
        MotEvent_Sound(0x10, t, 2, 3, speed);
        MotEvent_Attack(0xE, t, 0, 0x78, speed);
        MotEvent_Attack(0x16, t, 3, 0, speed);
        break;
    case 0x12F:
        MotEvent_Sound(0x1E, t, 2, 3, speed);
        func_0056AB70(0x2E, t, 0, 0, speed);
        MotEvent_Attack(0xA, t, 0, 0x83, speed);
        MotEvent_Attack(0x26, t, 3, 0, speed);
        MotEvent_Attack(0x28, t, 0, 0x84, speed);
        MotEvent_Attack(0x32, t, 3, 0, speed);
        break;
    case 0x130:
        func_0056AB70(0x20, t, 0, 0, speed);
        break;
    case 0x172:
        func_0056AB70(0x10, t, 0, 0, speed);
        break;
    case 0x174:
        func_0056AB70(0x10, t, 0, 0, speed);
        break;
    }

    switch ((u16)t->layers[0].frame) {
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

/* Restores the level of stream channel 0 and resumes it. */
void func_005C0800(void) {
    restore_channel_level_and_unpause(0);
}

/* Stops stream channel 0. */
void func_005C0810(void) {
    stop_stream_channel_after_backend_noop(0);
}

/* Clears the cutscene transition tables and their counts. */
void clear_cutscene_transition_tables_and_counts_candidate(void) {
    D_0023BD78 = 0;
    D_0023BD7C = 0;
    memset(D_003839B0, 0, sizeof(D_003839B0));
    memset(&D_0035FFD0, 0, sizeof(D_0035FFD0));
    memset(D_00755BA0, 0, sizeof(D_00755BA0));
}

/* Empty function. */
void func_005C25E0(void) {
}

/* Empty function. */
void func_005C5670(void) {
}

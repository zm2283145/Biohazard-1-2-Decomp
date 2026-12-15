// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 2 ONLY | game > player > motion events > motion_events_7_f2.c */
/* More File 2 versions of shared functions that differ from File 1 in shape: motion event schedules, action choices,
   the resource action block test, the room record pass and the child render work. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
void func_0056AB70(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);

/* Footstep schedule of the two motions 0x64A and 0x64B. */
void scenario1c_motion64a64b_kind0_audio(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0:
        break;
    case 0x64A:
        func_0056AB70(0x16, o, 0, 0, speed);
        func_0056AB70(0x27, o, 0, 0, speed);
        func_0056AB70(0x46, o, 0, 0, speed);
        break;
    case 0x64B:
        func_0056AB70(0x5D, o, 0, 0, speed);
        func_0056AB70(0x7F, o, 0, 0, speed);
        func_0056AB70(0xAC, o, 0, 0, speed);
        func_0056AB70(0xC5, o, 0, 0, speed);
        func_0056AB70(0xDC, o, 0, 0, speed);
        break;
    }
}

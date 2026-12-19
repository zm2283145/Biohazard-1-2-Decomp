// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 2 ONLY | game > player > motion events > scenario_footsteps_f2.c */
/* File 2's copy of the footstep schedule for two motions (0x64A and 0x64B) of scenario 0x1C. File 1's copy is in
   motion_events.c; this file is separate only because File 2 builds it with another compiler version (see the first
   line). */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
void Actor_SoundAtFrame(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);

/* Footstep schedule of the two motions 0x64A and 0x64B.
   File 2 only. */
void Char_PlayMotion64A64BFootsteps(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0:
        break;
    case 0x64A:
        Actor_SoundAtFrame(0x16, o, 0, 0, speed);
        Actor_SoundAtFrame(0x27, o, 0, 0, speed);
        Actor_SoundAtFrame(0x46, o, 0, 0, speed);
        break;
    case 0x64B:
        Actor_SoundAtFrame(0x5D, o, 0, 0, speed);
        Actor_SoundAtFrame(0x7F, o, 0, 0, speed);
        Actor_SoundAtFrame(0xAC, o, 0, 0, speed);
        Actor_SoundAtFrame(0xC5, o, 0, 0, speed);
        Actor_SoundAtFrame(0xDC, o, 0, 0, speed);
        break;
    }
}

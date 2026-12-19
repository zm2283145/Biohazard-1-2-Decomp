/* FILE 2 ONLY | game > sound > sound_6_f2.c */
/* Sound. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

void Enemy_PlaySoundAtFrame(s32 frame, Thing *t, s32 a, s32 b, f32 speed);

/* Plays the sounds of motions 0x15E, 0x15F and 0x161 at their frames.
   File 2 only. */
void func_0057A850(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x15E:
        Enemy_PlaySoundAtFrame(0x10, t, 8, 0, speed);
        break;
    case 0x15F:
        Enemy_PlaySoundAtFrame(0x24, t, 3, 2, speed);
        break;
    case 0x160:
        break;
    case 0x161:
        Enemy_PlaySoundAtFrame(4, t, 5, 0, speed);
        break;
    }
}

/* Plays the sounds of motions 0x65, 0xF0 and 0x132 at their frames.
   File 2 only. */
void func_005DAAA0(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x65:
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 2, speed);
        break;
    case 0xF0:
        Enemy_PlaySoundAtFrame(0x1E, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(0x60, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x96, t, 0, 2, speed);
        break;
    case 0x132:
        Enemy_PlaySoundAtFrame(8, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(0x5E, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(0xA8, t, 0, 2, speed);
        break;
    }
}

/* Plays the sounds of motions 0x64 and 0x6E at their frames.
   File 2 only. */
void func_006F08A0(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
        Enemy_PlaySoundAtFrame(4, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xC, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x14, t, 0, 2, speed);
        break;
    case 0x6E:
        Enemy_PlaySoundAtFrame(2, t, 4, 0, speed);
        break;
    }
}

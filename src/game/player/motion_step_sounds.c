// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > player > motion_step_sounds.c */
/* Plays frame-timed footstep and motion sound effects for actor clip ids 0x96..0xFD, picking the water or dry
   sound pair from D_0023AC08..D_0023AC18 according to the actor's water flag at 0x188. */

#include "common.h"
#include "ver.h"
#include "object.h"

typedef struct {
    s32 v[2];
} MotionSoundPair;

extern MotionSoundPair D_0023AC08;
extern MotionSoundPair D_0023AC10;
extern MotionSoundPair D_0023AC18;

void Enemy_PlaySoundAtFrame(s32 targetFrame, DrawObjFull *o, s32 sound, s32 bank, f32 frame);

/* Plays the frame-timed step and impact sounds for the actor's secondary motion clip at 0x1F2, choosing between
   dry and water sound ids from the actor's surface state at 0x188.
   Both games. */
void func_005EA8B0(DrawObjFull *o, f32 frame) {
    MotionSoundPair a = D_0023AC08;
    MotionSoundPair b = D_0023AC10;
    MotionSoundPair c = D_0023AC18;
    s8 idx;
    s8 bank;

    idx = FIELD(o, s8, 0x188);
    if (idx == 1) {
        bank = 0;
    } else {
        bank = 2;
    }
    switch (FIELD(o, u16, 0x1F2)) {
    case 0x96:
        Enemy_PlaySoundAtFrame(0x5A, o, a.v[idx], bank, frame);
        Enemy_PlaySoundAtFrame(0xAA, o, a.v[idx], bank, frame);
        break;
    case 0x97:
        Enemy_PlaySoundAtFrame(0x14, o, a.v[idx], bank, frame);
        Enemy_PlaySoundAtFrame(0x46, o, a.v[idx], bank, frame);
        break;
    case 0x98:
    case 0x99:
        Enemy_PlaySoundAtFrame(0, o, a.v[idx], bank, frame);
        break;
    case 0x9A:
        Enemy_PlaySoundAtFrame(8, o, a.v[idx], bank, frame);
        Enemy_PlaySoundAtFrame(0x46, o, a.v[idx], bank, frame);
        Enemy_PlaySoundAtFrame(0x82, o, 4, 0, frame);
        break;
    case 0x9C:
        Enemy_PlaySoundAtFrame(0xC, o, b.v[idx], 0, frame);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(0xC, o, a.v[idx], bank, frame);
        break;
    case 0xC9:
        Enemy_PlaySoundAtFrame(0x1E, o, 0xB, 0, frame);
        break;
    case 0xCA:
        Enemy_PlaySoundAtFrame(0xC, o, b.v[idx], 0, frame);
        break;
    case 0xCB:
        Enemy_PlaySoundAtFrame(0x22, o, a.v[idx], bank, frame);
        break;
    case 0xCC:
        Enemy_PlaySoundAtFrame(0, o, c.v[idx], 0, frame);
        Enemy_PlaySoundAtFrame(0x36, o, b.v[idx], 0, frame);
        break;
    case 0xFA:
    case 0xFB:
        Enemy_PlaySoundAtFrame(0x36, o, 7, 0, frame);
        break;
    case 0xFD:
        Enemy_PlaySoundAtFrame(0x10, o, b.v[idx], 0, frame);
        Enemy_PlaySoundAtFrame(0x1E, o, b.v[idx], 0, frame);
        break;
    }
}

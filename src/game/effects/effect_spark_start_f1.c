// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > effects > effect_spark_start_f1.c */
/* Effects: the start of a drifting spark. The file has its own compiler because the game's usual one drops the `& 0`
   that the original has. */

#include "common.h"

/* A drifting spark, as its start sets it up (an Obj250L). */
typedef struct {
    u8 pad0[1];
    s8 active;          /* 0x01 */
    u8 pad2[6];
    s8 unk8;            /* 0x08 */
    s8 unk9;            /* 0x09 */
    u8 padA[2];
    s16 unkC;           /* 0x0C */
    u8 padE[0x38 - 0xE];
    Vec3 pos;           /* 0x38 */
    Vec3 prev;          /* 0x44 */
    u8 pad50[0x98 - 0x50];
    s16 spin1;          /* 0x98 */
    s16 spin0;          /* 0x9A */
    s16 spin2;          /* 0x9C */
    u8 pad9E[0xC0 - 0x9E];
    f32 velX;           /* 0xC0 */
    f32 velY;           /* 0xC4 */
    f32 velZ;           /* 0xC8 */
    f32 unkCC;          /* 0xCC */
    f32 unkD0;          /* 0xD0 */
    f32 unkD4;          /* 0xD4 */
    Vec3 start;         /* 0xD8 */
    u8 padE4[0xF0 - 0xE4];
    f32 unkF0;          /* 0xF0 */
} SparkFx;

extern f32 D_00239D20;
extern f32 D_00239D24;
u16 random_number(s32 n);

/* Starts a drifting spark: shows it at its start position with two random spins, an upward speed and a random sideways
   drift, for 5 frames before it fades.
   File 1 only. */
void Effect_InitSpark(SparkFx *p) {
    p->active = 1;
    p->unk8 = 1;
    p->unk9 = 0;
    p->pos = p->start;
    p->prev = p->pos;
    p->spin0 = random_number(1) & 0x7FFF;
    p->spin1 = random_number(1) & 0x7FFF;
    p->spin2 = random_number(1) & 0;
    p->velX = (f32)(random_number(1) & 7) - 3.5f;
    p->velY = 5.0f;
    /* @bug: the random drift along z is overwritten at once. */
    p->velZ = (f32)(random_number(1) & 0xF) / 10.0f;
    p->velZ = 0.0f;
    p->unkCC = 0.0f;
    p->unkD0 = D_00239D20;
    p->unkD4 = 0.0f;
    p->unkC = 5;
    p->unkF0 = D_00239D24;
}

/* BOTH GAMES | game > enemies > regis licker > regis_licker_5.c */
/* Regis Licker (type 20). */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "regis_licker.h"

typedef struct {
    f32 x, y, z, w;
} Vec4;

/* The Regis Licker as the function that sets it up sees it. */
typedef struct RegisInitView {
    u8 pad0[0x1 - 0x0];
    s8 visible;             /* 0x1 */
    u8 pad2[0x8 - 0x2];
    s8 act[4];              /* 0x8 */
    s16 timerC;             /* 0xC */
    s16 timerE;             /* 0xE */
    u8 pad10[0x38 - 0x10];
    Vec3 pos;               /* 0x38 */
    Vec3 posBefore;         /* 0x44 */
    f32 rot[16];            /* 0x50: the matrix func_00340310 builds from the three angles */
    s16 angleX;             /* 0x90 */
    s16 angleY;             /* 0x92 */
    s16 angleZ;             /* 0x94 */
    u8 pad96[0xF0 - 0x96];
    f32 scale;              /* 0xF0 */
    u8 padF4[0xF6 - 0xF4];
    s8 unkF6;               /* 0xF6 */
    u8 padF7[0x190 - 0xF7];
    u32 drawFlags;          /* 0x190 */
    s32 unk194;             /* 0x194 */
    u8 pad198[0x1A8 - 0x198];
    s32 shadow;             /* 0x1A8 */
    Vec4 unk1AC;            /* 0x1AC */
    Vec4 unk1BC;            /* 0x1BC */
    u8 pad1CC[0x1D8 - 0x1CC];
    s32 unk1D8;             /* 0x1D8 */
    u8 pad1DC[0x520 - 0x1DC];
    s16 unk520;             /* 0x520 */
    u8 pad522[VER(0x544, 0x540) - 0x522];   /* File 2's offsets follow its Thing layout */
    s16 health;             /* 0x544 / 0x540 */
    u8 pad546[VER(0x551, 0x54D) - VER(0x546, 0x542)];
    s8 unk551;              /* 0x551 */
    s8 lookBone;            /* 0x552 */
    s8 castsShadow;         /* 0x553 */
    u8 pad554[VER(0xB98, 0xBB0) - VER(0x554, 0x550)];
    u8 set;                 /* 0xB98 / 0xBB0: its gEnemySets entry */
    u8 padB99[VER(0xBE8, 0xBFC) - VER(0xB99, 0xBB1)];
    u8 unkBE8[4];           /* 0xBE8 */
    u8 padBEC[VER(0xC36, 0xC54) - VER(0xBEC, 0xC00)];
    s8 unkC36;              /* 0xC36 */
    u8 padC37[VER(0xC70, 0xC8C) - VER(0xC37, 0xC55)];
    Vec4 unkC70;            /* 0xC70 */
    s8 unkC80;              /* 0xC80 */
    u8 padC81[VER(0xC94, 0xCB0) - VER(0xC81, 0xC9D)];
    u32 flagsC94;           /* 0xC94 */
    u8 padC98[VER(0xCE8, 0xD00) - VER(0xC98, 0xCB4)];
    s8 unkCE8;              /* 0xCE8 */
    u8 padCE9[VER(0xCFC, 0xD14) - VER(0xCE9, 0xD01)];
    s8 unkCFC;              /* 0xCFC */
    u8 padCFD[VER(0xD00, 0xD18) - VER(0xCFD, 0xD15)];
} RegisInitView;

extern s32 D_0023AC20[];        /* the blob shadow's first value */
extern s32 D_0023AC24[];
extern Vec4 *D_0023AC28[];
extern u8 gEnemySetsStartDelay[];         /* per enemy set (0x60 bytes each): seconds it waits first */
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void RegisLicker_StartFirstMotion(void *o);

/* Sets the Regis Licker up: its matrix, shadow and draw flags, then its first action: lying dead, waiting as long as
   its set says, or standing. In room 0x23 of scenario 2 it also gets a fixed height.
   Both games; File 2 lifts it in scenarios 0x15 to 0x17 instead of one room.
   Both games. */
void RegisLicker_Init(RegisInitView *o) {
    u8 seconds;

    func_00340310(o->angleX, o->angleY, o->angleZ, o->rot);
    o->visible = 1;
    o->castsShadow = VER(1, 0);   /* File 2 casts no blob shadow */
    o->scale = 1.0f;
    o->unkC80 = 0;
    o->unk520 = -1;
    o->shadow = D_0023AC20[0];
    o->unk1D8 = D_0023AC24[0];
    o->unkC70 = *D_0023AC28[0];
    o->unk1AC = o->unkC70;
    o->unk1BC = o->unk1AC;
    o->flagsC94 |= 0x40;
    o->flagsC94 |= 0x201;
    o->drawFlags = 0x20FFFF;
    o->unk194 = 0;
    o->unk551 = 4;
    o->lookBone = 0xE;
    o->unkCE8 = 0;
    o->unkCFC = 0;
    o->unkF6 = 0;
    memset(o->unkBE8, 0, 4);
    memset(&o->timerC, 0, 8);
    o->timerC = 0;
    if (!(o->health > 0 && !(gEnemySetsDead[o->set * 0x60] & 1))) {
        o->act[0] = 4;
        o->act[1] = 1;
        o->act[2] = 3;
        o->act[3] = 0;
        o->health = 0;
    } else {
        seconds = gEnemySetsStartDelay[o->set * 0x60];
        if (seconds > 0) {
            o->timerE = (s16)seconds * 60 / gFrameStep;
            o->act[0] = 1;
            o->act[1] = 2;
            o->act[2] = 0;
            o->act[3] = 0;
            o->unkC36 = 1;
        } else {
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            RegisLicker_SetStepTimers((Thing *)o);
            o->unkC36 = 1;
        }
    }
#ifdef VERSION_F2   /* File 2 lifts it in scenarios 0x15 to 0x17 */
    if (gOptions.scenario >= 0x15 && gOptions.scenario < 0x18) {
#else
    if (gOptionsScenario[0] == 2 && gOptionsScenario[1] == 0x23) {
#endif
        if (o->health <= 0) {
            o->pos.y = 300.0f;
        } else {
            o->pos.y = 611;
        }
    }
    gEnemySetsStartDelay[o->set * 0x60] = 0;
    o->posBefore = o->pos;
    RegisLicker_StartFirstMotion(o);
}

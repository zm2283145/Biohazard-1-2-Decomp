#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > script_range_step.h */
#ifndef SCRIPT_RANGE_STEP_H
#define SCRIPT_RANGE_STEP_H

/* Shared types, data declarations, and prototypes for Scr_PickRangeAction and
   Scr_RemapAbsentChars. */

#include "common.h"
#include "ver.h"
#include "character.h"
#include "enemy.h"
#include "thing.h"
#include "script.h"

typedef struct {
    u8 pad0[4];
    u8 kind;
    u8 pad5[3];
    u8 act[4];
    u8 padC[2];
    s16 waitFrames;
    u8 pad10[VER(0xBD4, 0xBEC) - 0x10];
    f32 targetDist;
    u8 padBD8[VER(0xD48, 0xD60) - VER(0xBD8, 0xBF0)];
    s16 retryWait;
    u8 padD4A[6];
    s16 altGate;
} RangeActionView;

typedef struct {
    u8 active;
    u8 pad1[3];
    u16 model;
    u8 pad6[114];
} AbsentNpcRec;

extern u8 gFrameStep;
extern u8 D_0023C02C;
extern s16 D_0023B3D0[4];
extern u8 D_007093F0[][2][16][4];
extern s32 D_0023BE14;
extern Character gPlayers[8];
extern AbsentNpcRec D_003614F0[64];
extern EnemySet gEnemySets[];

s32 func_006D4380(Thing *t);
s32 Scr_PickRangeAction(Enemy *e);
s32 Scr_RemapAbsentChars(void);

#endif

#else
#ifndef SCRIPT_RANGE_STEP_H
#define SCRIPT_RANGE_STEP_H

/* Shared types, data declarations, and prototypes for Scr_PickRangeAction and Scr_RemapAbsentChars. */

#include "common.h"
#include "ver.h"
#include "character.h"
#include "enemy.h"
#include "thing.h"
#include "script.h"

typedef struct {
    u8 pad0[4];
    u8 kind;
    u8 pad5[3];
    u8 act[4];
    u8 padC[2];
    s16 waitFrames;
    u8 pad10[VER(0xBD4, 0xBEC) - 0x10];
    f32 targetDist;
    u8 padBD8[VER(0xD48, 0xD60) - VER(0xBD8, 0xBF0)];
    s16 retryWait;
    u8 padD4A[6];
    s16 altGate;
} RangeActionView;

typedef struct {
    u8 active;
    u8 pad1[3];
    u16 model;
    u8 pad6[114];
} AbsentNpcRec;

extern u8 gFrameStep;
extern u8 D_0023C02C;
extern s16 D_0023B3D0[4];
extern u8 D_007093F0[][2][16][4];
extern s32 D_0023BE14;
extern Character gPlayers[8];
extern AbsentNpcRec D_003614F0[64];
extern EnemySet gEnemySets[];

s32 func_006D4380(Thing *t);
s32 Scr_PickRangeAction(Enemy *e);
s32 Scr_RemapAbsentChars(void);

#endif

#endif

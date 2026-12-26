#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > enemy_knock.h */
#ifndef ENEMY_KNOCK_H
#define ENEMY_KNOCK_H

#include "common.h"

/* A knockback: a push (vx, vz) dying away by (dx, dz) each frame. */
typedef struct Knock {
    s16 vx;             /* 0x00 */
    s16 vz;             /* 0x02 */
    u8 unk4[4];
    s16 dx;             /* 0x08 */
    s16 dz;             /* 0x0A */
    u8 unkC[4];
    u8 state;           /* 0x10: 0 off, 1 waiting (timer), 2 start, 3 running */
    u8 arg;             /* 0x11 */
    u8 timer;           /* 0x12 */
    u8 pad13;
} Knock;                /* 0x14 */

/* A knockback's strength (along x and z) and how many frames it lasts. */
typedef struct {
    s16 x;
    s16 z;
    s16 frames;
} KnockDef;

/* Two slots, one per push in Enemy_RunKnockbacks. */
extern KnockDef D_006DA968[2];      /* dog */
extern KnockDef gSeveredArmsKnockbacks[2];      /* severed arms */
extern KnockDef D_006D64E0[2];      /* Regis Licker */
extern KnockDef D_006D6FC8[2];      /* Leechman */
extern KnockDef D_006DAD40[2];      /* type 30, File 1 */
extern KnockDef D_0071CB80[2];      /* type 30, File 2 */
extern KnockDef D_006DE6A8[2];      /* Scissortail */
extern KnockDef D_006E4C78[2];      /* zombie */
extern KnockDef D_006FC1D8[2];      /* giant bee */

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > enemy_knock.h */
#ifndef ENEMY_KNOCK_H
#define ENEMY_KNOCK_H

#include "common.h"

/* A knockback: a push (vx, vz) dying away by (dx, dz) each frame. */
typedef struct Knock {
    s16 vx;             /* 0x00 */
    s16 vz;             /* 0x02 */
    u8 unk4[4];
    s16 dx;             /* 0x08 */
    s16 dz;             /* 0x0A */
    u8 unkC[4];
    u8 state;           /* 0x10: 0 off, 1 waiting (timer), 2 start, 3 running */
    u8 arg;             /* 0x11 */
    u8 timer;           /* 0x12 */
    u8 pad13;
} Knock;                /* 0x14 */

/* A knockback's strength (along x and z) and how many frames it lasts. */
typedef struct {
    s16 x;
    s16 z;
    s16 frames;
} KnockDef;

/* Two slots, one per push in Enemy_RunKnockbacks. */
extern KnockDef D_006DA968[2];      /* dog */
extern KnockDef D_006FFEE8[2];      /* severed arms */
extern KnockDef D_006D64E0[2];      /* Regis Licker */
extern KnockDef D_006D6FC8[2];      /* Leechman */
extern KnockDef D_006DAD40[2];      /* type 30, File 1 */
extern KnockDef D_0071CB80[2];      /* type 30, File 2 */
extern KnockDef D_006DE6A8[2];      /* Scissortail */
extern KnockDef D_006E4C78[2];      /* zombie */
extern KnockDef D_006FC1D8[2];      /* giant bee */

#endif

#else
#ifndef ENEMY_KNOCK_H
#define ENEMY_KNOCK_H

#include "common.h"

/* A knockback: a push (vx, vz) dying away by (dx, dz) each frame. */
typedef struct Knock {
    s16 vx;             /* 0x00 */
    s16 vz;             /* 0x02 */
    u8 unk4[4];
    s16 dx;             /* 0x08 */
    s16 dz;             /* 0x0A */
    u8 unkC[4];
    u8 state;           /* 0x10: 0 off, 1 waiting (timer), 2 start, 3 running */
    u8 arg;             /* 0x11 */
    u8 timer;           /* 0x12 */
    u8 pad13;
} Knock;                /* 0x14 */

/* A knockback's strength (along x and z) and how many frames it lasts. */
typedef struct {
    s16 x;
    s16 z;
    s16 frames;
} KnockDef;

/* Two slots, one per push in Enemy_RunKnockbacks. */
extern KnockDef D_006DA968[2];      /* dog */
extern KnockDef D_006FFEE8[2];      /* severed arms */
extern KnockDef D_006D64E0[2];      /* Regis Licker */
extern KnockDef D_006D6FC8[2];      /* Leechman */
extern KnockDef D_006DAD40[2];      /* type 30, File 1 */
extern KnockDef D_0071CB80[2];      /* type 30, File 2 */
extern KnockDef D_006DE6A8[2];      /* Scissortail */
extern KnockDef D_006E4C78[2];      /* zombie */
extern KnockDef D_006FC1D8[2];      /* giant bee */

#endif

#endif

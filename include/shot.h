#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > shot.h */
#ifndef SHOT_H
#define SHOT_H

#include "common.h"
#include "object.h"

/* A shot (0x1F0 bytes, pool gShots): what a fired weapon sends out, run by Shot_Update. */
typedef struct Shot {
    s8 active;          /* 0x00 */
    u8 unk1;
    u8 type;            /* 0x02: 9 */
    u8 item;            /* 0x03: the weapon (gRoomItems) */
    u8 kind;            /* 0x04: how it flies (Shot_Update's cases) */
    s8 weapon;          /* 0x05: (kind 0xF) its weapon (gWeapons) */
    u8 index;           /* 0x06: in the pool */
    u8 unk7[0xC - 0x7];
    s16 delay;          /* 0x0C: frames before it starts */
    u8 unkE[0x12 - 0xE];
    s16 life;           /* 0x12: frames left (-1: until it ends itself) */
    void *update;       /* 0x14 */
    void *draw;         /* 0x18 */
    struct Shot *next;  /* 0x1C */
    struct Shot *prev;  /* 0x20 */
    DrawObjFull *owner2; /* 0x24: who fired it (a second copy) */
    DrawObjFull *owner; /* 0x28: who fired it */
    u8 unk2C[4];
    u8 unk30;           /* 0x30 */
    u8 unk31;           /* 0x31: 0x40 less the shots free */
    u8 unk32[0x38 - 0x32];
    f32 pos[3];         /* 0x38 */
    u8 unk44[0x50 - 0x44];
    Mat44 mtx;          /* 0x50 */
    s16 rot[4];         /* 0x90 */
    u8 unk98[0xC0 - 0x98];
    s32 unkC0;          /* 0xC0 */
    s32 unkC4;          /* 0xC4 */
    s32 unkC8;          /* 0xC8 */
    u8 unkCC[0x1F0 - 0xCC];
} Shot;

#endif
#elif defined(UPSTREAM_F2_PORT)
#ifndef SHOT_H
#define SHOT_H

#include "common.h"
#include "object.h"

/* A shot (0x1F0 bytes, pool D_003BD5B0): what a fired weapon sends out, run by Shot_Update. */
typedef struct Shot {
    s8 active;          /* 0x00 */
    u8 unk1;
    u8 type;            /* 0x02: 9 */
    u8 item;            /* 0x03: the weapon (gRoomItems) */
    u8 kind;            /* 0x04: how it flies (Shot_Update's cases) */
    s8 weapon;          /* 0x05: (kind 0xF) its weapon (gWeapons) */
    u8 index;           /* 0x06: in the pool */
    u8 unk7[0xC - 0x7];
    s16 delay;          /* 0x0C */
    u8 unkE[0x12 - 0xE];
    s16 life;           /* 0x12: frames left (-1: until it ends itself) */
    void *update;       /* 0x14 */
    void *draw;         /* 0x18 */
    struct Shot *next;  /* 0x1C */
    struct Shot *prev;  /* 0x20 */
    DrawObjFull *owner2; /* 0x24: who fired it (a second copy) */
    DrawObjFull *owner; /* 0x28: who fired it */
    u8 unk2C[4];
    u8 unk30;           /* 0x30 */
    u8 unk31;           /* 0x31: 0x40 less the shots free */
    u8 unk32[0x38 - 0x32];
    f32 pos[3];         /* 0x38 */
    u8 unk44[0x50 - 0x44];
    Mat44 mtx;          /* 0x50 */
    s16 rot[4];         /* 0x90 */
    u8 unk98[0xC0 - 0x98];
    s32 unkC0;          /* 0xC0 */
    s32 unkC4;          /* 0xC4 */
    s32 unkC8;          /* 0xC8 */
    u8 unkCC[0x1F0 - 0xCC];
} Shot;

#endif

#else
#ifndef SHOT_H
#define SHOT_H

#include "common.h"
#include "object.h"

/* A shot (0x1F0 bytes, pool D_003BD5B0): what a fired weapon sends out, run by Shot_Update. */
typedef struct Shot {
    s8 active;          /* 0x00 */
    u8 unk1;
    u8 type;            /* 0x02: 9 */
    u8 item;            /* 0x03: the weapon (gRoomItems) */
    u8 kind;            /* 0x04: how it flies (Shot_Update's cases) */
    s8 weapon;          /* 0x05: (kind 0xF) its weapon (gWeapons) */
    u8 index;           /* 0x06: in the pool */
    u8 unk7[0x12 - 0x7];
    s16 life;           /* 0x12: frames left (-1: until it ends itself) */
    void *update;       /* 0x14 */
    void *draw;         /* 0x18 */
    struct Shot *next;  /* 0x1C */
    struct Shot *prev;  /* 0x20 */
    DrawObjFull *owner2; /* 0x24: who fired it (a second copy) */
    DrawObjFull *owner; /* 0x28: who fired it */
    u8 unk2C[4];
    u8 unk30;           /* 0x30 */
    u8 unk31;           /* 0x31: 0x40 less the shots free */
    u8 unk32[0x38 - 0x32];
    f32 pos[3];         /* 0x38 */
    u8 unk44[0x50 - 0x44];
    Mat44 mtx;          /* 0x50 */
    s16 rot[4];         /* 0x90 */
    u8 unk98[0xC0 - 0x98];
    s32 unkC0;          /* 0xC0 */
    s32 unkC4;          /* 0xC4 */
    s32 unkC8;          /* 0xC8 */
    u8 unkCC[0x1F0 - 0xCC];
} Shot;

#endif

#endif

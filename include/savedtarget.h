#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > savedtarget.h */
#ifndef SAVEDTARGET_H
#define SAVEDTARGET_H

#include "common.h"
#include "ver.h"

/* A thing as the saved-target checks see it: its last seen target's offset and how far its heading is off (the block
   from 0xCA4 sits 0x18 higher in File 2). */
typedef struct {
    u8 pad0[0x38];
    f32 pos[3];             /* 0x038 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                /* 0x092 */
#ifdef VERSION_F2
    u8 pad94[2855];
    u8 unkBA3;                       /* 0xBBB */
    u8 unkBBC[256];
#else
    u8 pad94[2831];
    u8 unkBA3;                       /* 0xBA3 */
    u8 unkBA4[256];
#endif
    f32 savedPos[3];        /* 0xCA4: where its target was last seen */
    f32 toTarget[3];        /* 0xCB0: from the thing to that place */
    u8 padCBC[2];
    s16 savedYaw;           /* 0xCBE */
    s16 turnError;          /* 0xCC0: how far its heading is from the saved one */
    u8 hasSaved;            /* 0xCC2: a target was saved */
    u8 savedKind;           /* 0xCC3 */
    u8 padCC4[0xCCA - 0xCC4];
    u8 farBand;             /* 0xCCA: the target is more than 200 away */
} SavedTargetThing;

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > savedtarget.h */
#ifndef SAVEDTARGET_H
#define SAVEDTARGET_H

#include "common.h"
#include "ver.h"

/* A thing as the saved-target checks see it: its last seen target's offset and how far its heading is off (the block
   from 0xCA4 sits 0x18 higher in File 2). */
typedef struct {
    u8 pad0[0x38];
    f32 pos[3];             /* 0x038 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                /* 0x092 */
#ifdef VERSION_F2
    u8 pad94[2855];
    u8 unkBA3;                       /* 0xBBB */
    u8 unkBBC[256];
#else
    u8 pad94[2831];
    u8 unkBA3;                       /* 0xBA3 */
    u8 unkBA4[256];
#endif
    f32 savedPos[3];        /* 0xCA4: where its target was last seen */
    f32 toTarget[3];        /* 0xCB0: from the thing to that place */
    u8 padCBC[2];
    s16 savedYaw;           /* 0xCBE */
    s16 turnError;          /* 0xCC0: how far its heading is from the saved one */
    u8 hasSaved;            /* 0xCC2: a target was saved */
    u8 savedKind;           /* 0xCC3 */
    u8 padCC4[0xCCA - 0xCC4];
    u8 farBand;             /* 0xCCA: the target is more than 200 away */
} SavedTargetThing;

#endif

#else
#ifndef SAVEDTARGET_H
#define SAVEDTARGET_H

#include "common.h"
#include "ver.h"

/* A thing as the saved-target checks see it: its last seen target's offset and how far its heading is off (the block
   from 0xCA4 sits 0x18 higher in File 2). */
typedef struct {
    u8 pad0[0x38];
    f32 pos[3];             /* 0x038 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                /* 0x092 */
#ifdef VERSION_F2
    u8 pad94[VER(2855, 2855)];
    u8 unkBA3;                       /* 0xBBB */
    u8 unkBBC[256];
#else
    u8 pad94[ENM(0xBA3) - 0x94];
    u8 unkBA3;                       /* 0xBA3 (PAL: 0xBBB, as the enemy fields move) */
    u8 unkBA4[256];
#endif
    f32 savedPos[3];        /* 0xCA4: where its target was last seen */
    f32 toTarget[3];        /* 0xCB0: from the thing to that place */
    u8 padCBC[2];
    s16 savedYaw;           /* 0xCBE */
    s16 turnError;          /* 0xCC0: how far its heading is from the saved one */
    u8 hasSaved;            /* 0xCC2: a target was saved */
    u8 savedKind;           /* 0xCC3 */
    u8 padCC4[0xCCA - 0xCC4];
    u8 farBand;             /* 0xCCA: the target is more than 200 away */
} SavedTargetThing;

#endif

#endif

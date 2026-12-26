/* BOTH GAMES | include > pose_anchor_tasks.h */
/* The tasks that copy one actor's pose matrices onto another's model (Task_CopyMatricesScaledByFrame and its File 1
   twin): the job, its owner and source, and their model banks. */
#ifndef POSE_ANCHOR_TASKS_H
#define POSE_ANCHOR_TASKS_H

#include "common.h"
#include "ver.h"

/* A 4x4 matrix as 16 words. */
typedef struct AnchorMtx {
    s32 w[16];
} AnchorMtx;

/* The model bank of a source actor. */
typedef struct AnchorSrcBank {
    u8 pad00[0x870];
    AnchorMtx *mtx;         /* 0x870: the pose matrix */
} AnchorSrcBank;

/* The actor whose pose is copied. */
typedef struct AnchorSrc {
    u8 pad00[0x34];
    AnchorSrcBank *bank;    /* 0x034 */
    u8 pad38[0x92 - 0x38];
    u16 yaw;                /* 0x092 */
    u8 pad94[0xB4 - 0x94];
    f32 push[3];            /* 0x0B4 */
} AnchorSrc;

/* The model bank of an owner: one destination matrix pointer per job slot. */
typedef struct AnchorBank {
    u8 pad00[0x81C];
    AnchorMtx *dst[1];      /* 0x81C: indexed by the job's slot */
} AnchorBank;

typedef struct AnchorOwner {
    u8 pad00[0x24];
    AnchorSrc *src;         /* 0x024 */
    u8 pad28[0x34 - 0x28];
    AnchorBank *bank;       /* 0x034 */
    u8 pad38[0xF4 - 0x38];
    s8 flagsF4[4];          /* 0x0F4: File 1 uses only [3]; File 2 one per job slot */
    u8 padF8[0x1E4 - 0xF8];
    f32 frame;              /* 0x1E4 */
    u8 pad1E8[0x1F2 - 0x1E8];
    u16 state;              /* 0x1F2 */
    u8 pad1F4[VER(0xD32, 0xD4A) - 0x1F4];
    s8 done;                /* 0xD32 / 0xD4A */
} AnchorOwner;

typedef struct AnchorJob {
    u8 pad00[3];
    u8 slot;                /* 0x03 */
    u8 unk04;               /* 0x04: File 2 picks the owner's flag by its low two bits */
    u8 pad05[3];
    u8 step;                /* 0x08 */
    u8 pad09[0x24 - 0x9];
    AnchorSrc *src;         /* 0x24 */
    AnchorOwner *owner;     /* 0x28 */
} AnchorJob;

#endif

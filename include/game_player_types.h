#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > game_player_types.h */
#ifndef GAME_PLAYER_TYPES_H
#define GAME_PLAYER_TYPES_H

#include "common.h"

typedef struct {
    s8 kind;
    s8 size;
    s8 pad2;
    s8 type;
    s8 slot;
    s8 set;
    s16 count;
    u8 tail[0x28];
} ClaimMsg;

typedef struct {
    u8 type;
    u8 len;
    u8 unk2[2];
    s16 id;
    s8 on;
    u8 unk7[0x29];
} FlagMsg;

typedef struct MotRec {
    s32 motion;
    f32 start;
    f32 blend;
} MotRec;

typedef struct {
    u8 pad0[0x214];
    f32 ramp;           /* 0x214 */
} RampFx;

typedef struct {
    u8 pad0[0x10];
    s8 cols;            /* 0x10 */
    s8 rows;            /* 0x11 */
    s16 delay;          /* 0x12 */
    s16 interval;       /* 0x14 */
} SheetGrid;

typedef struct {
    u8 pad0[0x20C];
    f32 eventFrame; /* 0x20C */
    u8 pad210;
    s8 trackFlags; /* 0x211: 0x40 once the motion has played out */
} UseMotionView;

typedef struct {
    f32 v[3];
} Vec3Copy;

typedef struct {
    f32 v[3];
} StepVec3Val;

typedef struct {
    u8 pad00[0x12];
    s16 alignFrames; /* 0x12: frames left of the alignment */
} AlignFramesView;

typedef struct CurveMatrixOwner {
    u8 unk0[0x180];
    f32 matrix[16];     /* 0x180 */
} CurveMatrixOwner;

typedef struct CurveRef {
    void *keys;
    s32 count;
} CurveRef;

#endif
#else
/* BOTH GAMES | include > game_player_types.h */
#ifndef GAME_PLAYER_TYPES_H
#define GAME_PLAYER_TYPES_H

#include "common.h"

typedef struct {
    s8 kind;
    s8 size;
    s8 pad2;
    s8 type;
    s8 slot;
    s8 set;
    s16 count;
    u8 tail[0x28];
} ClaimMsg;

typedef struct {
    u8 type;
    u8 len;
    u8 unk2[2];
    s16 id;
    s8 on;
    u8 unk7[0x29];
} FlagMsg;

typedef struct MotRec {
    s32 motion;
    f32 start;
    f32 blend;
} MotRec;

typedef struct {
    u8 pad0[0x214];
    f32 ramp;           /* 0x214 */
} RampFx;

typedef struct {
    u8 pad0[0x10];
    s8 cols;            /* 0x10 */
    s8 rows;            /* 0x11 */
    s16 delay;          /* 0x12 */
    s16 interval;       /* 0x14 */
} SheetGrid;

typedef struct {
    u8 pad0[0x20C];
    f32 eventFrame; /* 0x20C */
    u8 pad210;
    s8 trackFlags; /* 0x211: 0x40 once the motion has played out */
} UseMotionView;

typedef struct {
    f32 v[3];
} Vec3Copy;

#ifndef STEP_VEC3_VAL_DEFINED
#define STEP_VEC3_VAL_DEFINED
typedef struct {
    f32 v[3];
} StepVec3Val;
#endif

typedef struct {
    u8 pad00[0x12];
    s16 alignFrames; /* 0x12: frames left of the alignment */
} AlignFramesView;

typedef struct CurveMatrixOwner {
    u8 unk0[0x180];
    f32 matrix[16];     /* 0x180 */
} CurveMatrixOwner;

typedef struct CurveRef {
    void *keys;
    s32 count;
} CurveRef;

#endif
#endif

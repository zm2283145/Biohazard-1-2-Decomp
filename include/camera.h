#ifndef CAMERA_H
#define CAMERA_H

#include "common.h"

/* The camera (main's data at 0x306320), handed to the renderer with flSetRenderState(0x18, ...). */
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 width;          /* 0x08: 0x280, or 0x200 when Options.unkF is set */
    s32 height;         /* 0x0C */
    s32 unk10;
    f32 unk14;          /* 0x14 */
    Vec3 pos;           /* 0x18 */
    Vec3 target;        /* 0x24 */
    Vec3 unk30;
    Vec3 up;            /* 0x3C */
    Vec3 unk48;
    f32 unk54;          /* 0x54 */
    f32 far;            /* 0x58 */
    f32 near;           /* 0x5C */
    f32 fov;            /* 0x60: degrees */
    s32 unk64;
    s32 unk68;
    s32 roll;           /* 0x6C */
} Camera;

/* A message's cut: 12 channels of keys over time (install_camera_chunk_channels starts one). */
typedef struct {
    f32 val;            /* 0x00 */
    f32 time;           /* 0x04 */
    f32 in;             /* 0x08 */
    f32 out;            /* 0x0C */
} CutKey;

typedef struct {
    s8 on;              /* 0x00 */
    u8 unk1[3];
    f32 time;           /* 0x04 */
    f32 end;            /* 0x08 */
    CutKey *keys[12];   /* 0x0C: each channel's key now (NULL: none) */
    f32 val[12];        /* 0x3C: 0 roll (radians), 1-3 the eye, 4 the lens, 5-7 the target;
                                 8 isn't interpolated */
} CutWork;

extern CutWork D_0035FF60;
extern Camera gCamera;
extern Mat44 gViewMatrix;        /* the view matrix */

#endif

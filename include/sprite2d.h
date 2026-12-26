#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > sprite2d.h */
#ifndef SPRITE2D_H
#define SPRITE2D_H

#include "common.h"

/* Flat 2D shapes in 640x448 screen coordinates (sprite2d.c). */

typedef struct {
    s16 x0, y0;
    s16 x1, y1;
    u32 color;          /* 0x08: 0xAARRGGBB */
} Rect2D;               /* 0x0C */

typedef struct {
    s16 x, y, w, h;
    u32 color;          /* 0x08: 0xAARRGGBB */
    s16 u0, v0, u1, v1; /* 0x0C */
} Sprite2D;             /* 0x14 */

typedef struct {
    s16 x0, y0, x1, y1, x2, y2;
    u32 color;          /* 0x0C: 0xAARRGGBB */
    s16 u0, v0, u1, v1, u2, v2;
} Tri2D;                /* 0x1C */

/* The other fl primitives' arguments (sprite2d.c). */
typedef struct {
    s16 x0, y0, x1, y1, x2, y2;
    u32 color;          /* 0x0C */
} FlatTri2D;            /* 0x10 */

typedef struct {
    s16 x0, y0, x1, y1, x2, y2;
    s16 u0, v0, u1, v1, u2, v2; /* 0x0C */
} TexTri2D;             /* 0x18 */

typedef struct {
    f32 x0, y0, z0, q0;
    f32 x1, y1, z1, q1; /* 0x10 */
    u32 color;          /* 0x20 */
} Sprite3D;             /* 0x24 */

typedef struct {
    f32 x0, y0, z0, q0;
    f32 x1, y1, z1, q1; /* 0x10 */
    u32 color;          /* 0x20 */
    f32 s0, t0, s1, t1; /* 0x24 */
} TexSprite3D;          /* 0x34 */

typedef struct {
    f32 v0[3], v1[3];
    u32 color[2];       /* 0x18 */
} WorldLine;               /* 0x20 */

typedef struct {
    f32 v0[3], v1[3];
    u32 color;          /* 0x18 */
} WorldSprite;          /* 0x1C */

typedef struct {
    f32 v0[3], v1[3];
    u32 color;          /* 0x18 */
    f32 s0, t0, s1, t1; /* 0x1C */
} TexWorldSprite;       /* 0x2C */

typedef struct {
    f32 v0[3], v1[3], v2[3];
    u32 color[3];       /* 0x24 */
    f32 st[3][2];       /* 0x30 */
} WorldTri;             /* 0x48 */

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > sprite2d.h */
#ifndef SPRITE2D_H
#define SPRITE2D_H

#include "common.h"

/* Flat 2D shapes in 640x448 screen coordinates (sprite2d.c). */

typedef struct {
    s16 x0, y0;
    s16 x1, y1;
    u32 color;          /* 0x08: 0xAARRGGBB */
} Rect2D;               /* 0x0C */

typedef struct {
    s16 x, y, w, h;
    u32 color;          /* 0x08: 0xAARRGGBB */
    s16 u0, v0, u1, v1; /* 0x0C */
} Sprite2D;             /* 0x14 */

typedef struct {
    s16 x0, y0, x1, y1, x2, y2;
    u32 color;          /* 0x0C: 0xAARRGGBB */
    s16 u0, v0, u1, v1, u2, v2;
} Tri2D;                /* 0x1C */

/* The other fl primitives' arguments (sprite2d.c). */
typedef struct {
    s16 x0, y0, x1, y1, x2, y2;
    u32 color;          /* 0x0C */
} FlatTri2D;            /* 0x10 */

typedef struct {
    s16 x0, y0, x1, y1, x2, y2;
    s16 u0, v0, u1, v1, u2, v2; /* 0x0C */
} TexTri2D;             /* 0x18 */

typedef struct {
    f32 x0, y0, z0, q0;
    f32 x1, y1, z1, q1; /* 0x10 */
    u32 color;          /* 0x20 */
} Sprite3D;             /* 0x24 */

typedef struct {
    f32 x0, y0, z0, q0;
    f32 x1, y1, z1, q1; /* 0x10 */
    u32 color;          /* 0x20 */
    f32 s0, t0, s1, t1; /* 0x24 */
} TexSprite3D;          /* 0x34 */

typedef struct {
    f32 v0[3], v1[3];
    u32 color[2];       /* 0x18 */
} WorldLine;               /* 0x20 */

typedef struct {
    f32 v0[3], v1[3];
    u32 color;          /* 0x18 */
} WorldSprite;          /* 0x1C */

typedef struct {
    f32 v0[3], v1[3];
    u32 color;          /* 0x18 */
    f32 s0, t0, s1, t1; /* 0x1C */
} TexWorldSprite;       /* 0x2C */

typedef struct {
    f32 v0[3], v1[3], v2[3];
    u32 color[3];       /* 0x24 */
    f32 st[3][2];       /* 0x30 */
} WorldTri;             /* 0x48 */

#endif

#else
#ifndef SPRITE2D_H
#define SPRITE2D_H

#include "common.h"

/* Flat 2D shapes in 640x448 screen coordinates (sprite2d.c). */

typedef struct {
    s16 x0, y0;
    s16 x1, y1;
    u32 color;          /* 0x08: 0xAARRGGBB */
} Rect2D;               /* 0x0C */

typedef struct {
    s16 x, y, w, h;
    u32 color;          /* 0x08: 0xAARRGGBB */
    s16 u0, v0, u1, v1; /* 0x0C */
} Sprite2D;             /* 0x14 */

typedef struct {
    s16 x0, y0, x1, y1, x2, y2;
    u32 color;          /* 0x0C: 0xAARRGGBB */
    s16 u0, v0, u1, v1, u2, v2;
} Tri2D;                /* 0x1C */

/* The other fl primitives' arguments (sprite2d.c). */
typedef struct {
    s16 x0, y0, x1, y1, x2, y2;
    u32 color;          /* 0x0C */
} FlatTri2D;            /* 0x10 */

typedef struct {
    s16 x0, y0, x1, y1, x2, y2;
    s16 u0, v0, u1, v1, u2, v2; /* 0x0C */
} TexTri2D;             /* 0x18 */

typedef struct {
    f32 x0, y0, z0, q0;
    f32 x1, y1, z1, q1; /* 0x10 */
    u32 color;          /* 0x20 */
} Sprite3D;             /* 0x24 */

typedef struct {
    f32 x0, y0, z0, q0;
    f32 x1, y1, z1, q1; /* 0x10 */
    u32 color;          /* 0x20 */
    f32 s0, t0, s1, t1; /* 0x24 */
} TexSprite3D;          /* 0x34 */

typedef struct {
    f32 v0[3], v1[3];
    u32 color[2];       /* 0x18 */
} WorldLine;               /* 0x20 */

typedef struct {
    f32 v0[3], v1[3];
    u32 color;          /* 0x18 */
} WorldSprite;          /* 0x1C */

typedef struct {
    f32 v0[3], v1[3];
    u32 color;          /* 0x18 */
    f32 s0, t0, s1, t1; /* 0x1C */
} TexWorldSprite;       /* 0x2C */

typedef struct {
    f32 v0[3], v1[3], v2[3];
    u32 color[3];       /* 0x24 */
    f32 st[3][2];       /* 0x30 */
} WorldTri;             /* 0x48 */

#endif

#endif

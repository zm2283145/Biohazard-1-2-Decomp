#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > demoui.h */
#ifndef DEMOUI_H
#define DEMOUI_H

#include "common.h"

/* DEMO.BIN: a screen element (0x48 bytes) of the title and list screens. */
typedef struct {
    s16 used;
    s16 visible;        /* 0x02 */
    u8 anim;            /* 0x04 */
    u8 unk5[3];
    s16 timer;          /* 0x08 */
    u8 unkA[4];
    s16 frame;          /* 0x0E */
    s32 alpha;          /* 0x10 */
    s32 phase;          /* 0x14 */
    u8 unk18[8];
    s16 x, y, w, h;     /* 0x20 */
    s16 u0, v0, u1, v1; /* 0x28 */
    s32 page;           /* 0x30 */
    s32 b;              /* 0x34 */
    s16 c;              /* 0x38 */
    s16 d;              /* 0x3A */
    s16 bx, by, bw, bh; /* 0x3C: where it started */
    u32 color;          /* 0x44 */
} UiElem;               /* 0x48 */

/* A picture for an element, from a table entry. */
typedef struct {
    u8 page, b, c, d;
    s16 x, y, w, h;
    s16 u0, v0, u1, v1;
} UiDef;                /* 0x14 */

/* A picture piece: where, the colour and the texture rectangle (u1 and v1 given as sizes in some tables). */
typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} SpriteBox;                /* 0x14 */

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > demoui.h */
#ifndef DEMOUI_H
#define DEMOUI_H

#include "common.h"

/* DEMO.BIN: a screen element (0x48 bytes) of the title and list screens. */
typedef struct {
    s16 used;
    s16 visible;        /* 0x02 */
    u8 anim;            /* 0x04 */
    u8 unk5[3];
    s16 timer;          /* 0x08 */
    u8 unkA[4];
    s16 frame;          /* 0x0E */
    s32 alpha;          /* 0x10 */
    s32 phase;          /* 0x14 */
    u8 unk18[8];
    s16 x, y, w, h;     /* 0x20 */
    s16 u0, v0, u1, v1; /* 0x28 */
    s32 page;           /* 0x30 */
    s32 b;              /* 0x34 */
    s16 c;              /* 0x38 */
    s16 d;              /* 0x3A */
    s16 bx, by, bw, bh; /* 0x3C: where it started */
    u32 color;          /* 0x44 */
} UiElem;               /* 0x48 */

/* A picture for an element, from a table entry. */
typedef struct {
    u8 page, b, c, d;
    s16 x, y, w, h;
    s16 u0, v0, u1, v1;
} UiDef;                /* 0x14 */

/* A picture piece: where, the colour and the texture rectangle (u1 and v1 given as sizes in some tables). */
typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} SpriteBox;                /* 0x14 */

#endif

#else
#ifndef DEMOUI_H
#define DEMOUI_H

#include "common.h"

/* DEMO.BIN: a screen element (0x48 bytes) of the title and list screens. */
typedef struct {
    s16 used;
    s16 visible;        /* 0x02 */
    u8 anim;            /* 0x04 */
    u8 unk5[3];
    s16 timer;          /* 0x08 */
    u8 unkA[4];
    s16 frame;          /* 0x0E */
    s32 alpha;          /* 0x10 */
    s32 phase;          /* 0x14 */
    u8 unk18[8];
    s16 x, y, w, h;     /* 0x20 */
    s16 u0, v0, u1, v1; /* 0x28 */
    s32 page;           /* 0x30 */
    s32 b;              /* 0x34 */
    s16 c;              /* 0x38 */
    s16 d;              /* 0x3A */
    s16 bx, by, bw, bh; /* 0x3C: where it started */
    u32 color;          /* 0x44 */
} UiElem;               /* 0x48 */

/* A picture for an element, from a table entry. */
typedef struct {
    u8 page, b, c, d;
    s16 x, y, w, h;
    s16 u0, v0, u1, v1;
} UiDef;                /* 0x14 */

/* A picture piece: where, the colour and the texture rectangle (u1 and v1 given as sizes in some tables). */
typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} SpriteBox;                /* 0x14 */

#endif

#endif

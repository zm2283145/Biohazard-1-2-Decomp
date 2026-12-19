/* BOTH GAMES | engine > models and animation > motion.c */
/* Motion keys (chunk.c loads them): a track's first and last key times. Key layouts by kind:
   0x11 {u16, s16 time}, 0x12 {u16, s16 time, u16, u16}, 0x13 {u32, u16, s16 time, u16, u16},
   0x21 {f32, f32 time}, 0x22 {f32, f32 time, f32, f32}, 0x23 {u32, f32, f32 time, f32, f32}. */
#include "common.h"

typedef struct {
    u8 kind;
    u8 interp;
    u16 n;
    u32 keys;           /* offset from D_0023BACC */
} MotionTrack;

extern u32 D_0023BACC;          /* the motions' base address */

f32 plGetFcurveEndTime(MotionTrack *t);

/* plFCVSetBaseAddress: Capcom's shared library, animation curve set base address.
   Sets the base address of the animation curve data.
   Both games. */
// src: MH1-SYM 0x00192E30
void plFCVSetBaseAddress(u32 base) {
    D_0023BACC = base;
}

/* Hermite interpolation at time t between key (t0, p0) with slope m0 and key (t1, p1) with
   slope m1.
   Both games. */
// src: MH1-SYM 0x00192E40
f32 plFCVFcurveInterpolateHermite(f32 t, f32 p0, f32 t0, f32 m0, f32 p1, f32 t1, f32 m1) {
    f32 x = t - t0;
    f32 inv = 1.0f / (t1 - t0);
    f32 inv2 = inv * inv;
    f32 x2 = x * x;
    f32 b = x2 * inv;
    f32 c = inv2 * (x2 * x);
    f32 e = 2.0f * c * inv;
    f32 a = 3.0f * x2 * inv2;

    return p0 * (1.0f + (e - a)) + p1 * (-e + a) + m0 * (x + (c - b - b)) + m1 * (c - b);
}

/* The first key's time.
   Both games. */
// src: MH1 0x00192EC0
f32 plGetFcurveStartTime(MotionTrack *t) {
    u8 *k = (u8 *)(t->keys + D_0023BACC);
    f32 f;

    switch (t->kind) {
    case 0x20:
        f = 0.0f;
        break;
    case 0x21:
        f = *(f32 *)(k + 4);
        break;
    case 0x22:
        f = *(f32 *)(k + 4);
        break;
    case 0x23:
        f = *(f32 *)(k + 8);
        break;
    case 0x10:
        f = 0.0f;
        break;
    case 0x11:
        f = *(s16 *)(k + 2);
        break;
    case 0x12:
        f = *(s16 *)(k + 2);
        break;
    case 0x13:
        f = *(s16 *)(k + 6);
        break;
    }
    return f;
}

/* Returns the end time of an animation curve.
   Both games. */
// src: MH1-SYM 0x00192FA0
f32 plGetFcurveTime(MotionTrack *t) {
    return plGetFcurveEndTime(t);
}

/* The last key's time.
   Both games. */
// src: MH1 0x00192FB0
f32 plGetFcurveEndTime(MotionTrack *t) {
    u8 *k = (u8 *)(t->keys + D_0023BACC);
    f32 f;

    switch (t->kind) {
    case 0x20:
        f = 0.0f;
        break;
    case 0x21:
        f = *(f32 *)(k + t->n * 8 - 4);
        break;
    case 0x22:
        f = *(f32 *)(k + t->n * 16 - 0xC);
        break;
    case 0x23:
        f = *(f32 *)(k + t->n * 20 - 0xC);
        break;
    case 0x10:
        f = 0.0f;
        break;
    case 0x11:
        f = *(s16 *)(k + t->n * 4 - 2);
        break;
    case 0x12:
        f = *(s16 *)(k + t->n * 8 - 6);
        break;
    case 0x13:
        f = *(s16 *)(k + t->n * 12 - 6);
        break;
    }
    return f;
}

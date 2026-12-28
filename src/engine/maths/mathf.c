/* BOTH GAMES | engine > maths > mathf.c */
/* Capcom's fl maths library, the part in plain C: absolute value, arc sine and its kin, floor, the conversion from the
   game's 16-bit angles to radians, and small wrappers that give the C library's float functions and the VU0 sine and
   cosine (fast_sincos_f1.s and fast_sincos_f2.s) the library's own names; also a 3x3 scale by a vector and a vector
      copy. The rest of the
   matrix and vector work runs on VU0, in engine_math.c.

   The game stores most angles as 16-bit numbers, 0x10000 to a full turn; flConvertStoR turns one into radians for
   the maths here. The names are Capcom's, from Monster Hunter's symbols (its files flm01.c to flm03.c); the ones
   marked as guesses in the symbol list follow their pattern. */
#include "capcom/common_9.h"
#include "capcom/engine_math.h"
#include "capcom/libm.h"

f32 modff(f32 x, f32 *ip);   /* not in libm.h */
/* The VU0 sine and cosine in fast_sincos_f1.s and fast_sincos_f2.s. vu0.h declares them too, but it cannot be
   included beside engine_math.h
   yet: vu0.h puts the matrix last in some fl prototypes, where Capcom's own debug data puts it first. */
f32 func_0018EDB0(f32 x);
f32 func_0018EED0(f32 x);
f32 flArcTan(f32 x);

extern f32 gPi;           /* pi */
extern f32 gMinusTwoPi;   /* -2 pi */

f32 gPi = 3.1415927f;

/* flmatScaleVector33: matrix maths, scale vector 33.
   m = m * (a scale by the vector scale's x, y and z), in the 3x3 part only.
   Both games. */
void flmatScaleVector33(f32 *m, const f32 *scale) {
    f32 scaleMtx[16];

    flmatMakeScale33(scaleMtx, scale[0], scale[1], scale[2]);
    flmatMul33_2(m, scaleMtx);
}

/* flvecCopy: vector maths, copy.
   Copies a three-float vector.
   Both games. */
// src: MH1 0x00173300
void flvecCopy(void *lpdst, const void *lpsrc) {
    f32 *dst = lpdst;
    const f32 *src = lpsrc;
    *(Vec3f *)dst = *(const Vec3f *)src;
}

/* A 16-bit angle (0x10000 to a full turn) in radians, from -pi to pi.
   Both games. */
f32 flConvertStoR(u32 angle) {
    f32 rad = 0.0054931640625f * angle; /* 360 / 0x10000: degrees */

    rad = gPi * rad / 180.0f;
    if (!(rad <= gPi)) {
        rad += gMinusTwoPi;
    }
    return rad;
}

/* flAbs: Capcom's low-level library, abs.
   The absolute value of x.
   Both games. */
// src: MH1 0x00173540
f32 flAbs(f32 x) {
    if (x < 0.0f) {
        x = -x;
    }
    return x;
}

/* flAbsSqrt: Capcom's low-level library, abs sqrt.
   The square root of the absolute value of x.
   Both games. */
f32 flAbsSqrt(f32 x) {
    return flSqrt(flAbs(x));
}

/* The arc cosine of x.
   Both games. */
// src: MH1-SYM 0x00173560
f32 flArcCos(f32 x) {
    return acosf(x);
}

/* The arc sine of x, worked out from the arc tangent of x / sqrt(1 - x^2).
   Both games. */
// src: MH1 0x00173570
f32 flArcSin(f32 x) {
    return flArcTan(x / flSqrt(1.0f + -x * x));
}

/* The arc tangent of x.
   Both games. */
// src: MH1-SYM 0x001735D0
f32 flArcTan(f32 x) {
    return atanf(x);
}

/* The arc tangent of y / x, in the right quarter of the circle.
   Both games. */
f32 flArcTan2(f32 y, f32 x) {
    return atan2f(y, x);
}

/* flSin: Capcom's low-level library, sin.
   The sine of x, on VU0.
   Both games. */
f32 flSin(f32 x) {
    return func_0018EDB0(x);
}

/* flCos: Capcom's low-level library, cos.
   The cosine of x, on VU0.
   Both games. */
f32 flCos(f32 x) {
    return func_0018EED0(x);
}

/* flFloor: Capcom's low-level library, floor.
   x rounded down.
   Both games. */
// src: MH1-SYM 0x00173660
f32 flFloor(f32 x) {
    return floorf(x);
}

/* flFraction: Capcom's low-level library, fraction.
   The part of x after the decimal point.
   Both games. */
f32 flFraction(f32 x) {
    f32 whole;

    return modff(x, &whole);
}

#ifndef VERSION_F2
u32 D_00239CB4 = 0xC0490FDBU;
#endif

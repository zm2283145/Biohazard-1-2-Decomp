/* BOTH GAMES | engine > maths > engine_math.c */
/* Capcom's fl maths library, the part that runs on the vector unit VU0: a fast sine and cosine, 4x4 matrices and
   3-vectors. Every model, camera and effect goes through these.

   A matrix is 16 floats, four rows of four, 16-byte aligned. A point p goes through it as
   p.x * row 0 + p.y * row 1 + p.z * row 2 + row 3, so m1 * m2 means "m1 first, then m2". Functions ending in 33 touch
   only the 3x3 rotation part and leave the translation (row 3) alone. flmatRot... multiply the matrix by rotations;
   flmatSet... first clear the rotation part (flmatInit33) and then rotate. Angles are in radians.

   The rotations are the place to start: RotateX, RotateY and RotateZ multiply by one rotation; every flmatRot and
   flmatSet function is a row of them. The names are Capcom's, from Monster Hunter's symbols (its files flvu02.c to
   flvu07.c, flm05.c, flvec01.c and flmat08.c); the ones marked as guesses in the symbol list follow their pattern.
   Most bodies are VU0 instructions, which C cannot express: some are asm functions, the rest C with an asm block.
   The code was first written for Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/engine_math.c. */
#include "capcom/common_9.h"
#include "capcom/syswork.h"
#include "capcom/model_2.h"
#include "capcom/engine_math.h"
#include "capcom/gs_regs.h"
#include "capcom/libm.h"
#pragma optimization_level 4

/* The identity matrix; declared here because its own header cannot be included with this compiler. */
extern f32 flPS2INITMATRIX[16];

#ifdef VERSION_F2
void flPS2SinCosFastTail(void);     /* File 2: the second piece of flPS2SinCosFast */
#endif

extern f32 gSinCosMinusPi;         /* -pi */
extern f32 gSinCosPi;              /* pi */
extern f32 gSinCosFold[4];         /* 1/pi, pi, 0, 0: for folding the angle */
extern f32 gSinCosSeries[4];       /* the sine polynomial's coefficients */

#ifdef VERSION_F2
u32 gMinusTwoPi[6] = {
    0xC0C90FDBU, 0xC0490FDBU, 0x40490FDBU, 0x43360B61U, 0x3A83126FU, 0x38C90FDBU,
};
#else
u32 gMinusTwoPi[2] = {
    0xC0C90FDBU, 0xC0490FDBU,
};
#endif

f32 gSinCosFold[4] = {
    0.318309873f, 3.14159274f, 0.0f, 0.0f,
};

f32 gSinCosSeries[4] = {
    2.60188699e-06f, -0.000198074136f, 0.0083330255f, -0.166666567f,
};

#ifndef VERSION_F2
f32 gSinCosPi = 3.1415927f;
#endif

/* flPS2SinCosFast: Capcom's PS2 hardware code, sin cos fast.
   out[0] = sin(x), out[1] = cos(x), out[2] = out[3] = 0, from a polynomial on VU0; the angle is first folded into
   -pi..pi. Static and placed before its callers, so the compiler knows which registers a call to it keeps.
   match: hand-written VU0 (integer and vector instructions, branches in delay slots); the C under NON_MATCHING says
   the same for reading and ports.
   Both games. */
#ifdef NON_MATCHING   /* the same in C, for reading and ports; the original is hand-written VU0 */
static void flPS2SinCosFast(f32 *out, f32 x) {
    f32 x2, x4, p;
    s32 neg;

    if (x <= -3.1415927f || !(x < 3.1415927f)) {
        s32 n = (s32)(x * 0.31830987f) + (0.0f < x);
        x -= (f32)(n & ~1) * 3.1415927f;
    }
    neg = x < 0.0f;
    if (neg) {
        x = 1.5707964f + x;
    } else {
        x = 1.5707964f - x;
    }
    x2 = x * x;
    x4 = x2 * x2;
    p = x + x2 * (-0.16666651f * x) + x4 * (0.0083339f * x) + x2 * x4 * (-0.00019807f * x) + x4 * x4 * (0.0000026017f * x);
    out[2] = 0.0f;
    out[3] = 0.0f;
    out[1] = p;
    p = sqrtf(1.0f - p * p);
    out[0] = neg ? -p : p;
}
#else
#ifdef VERSION_F2   /* File 2's symbol list starts a second piece at L_poly; the routine runs on into it */
static asm void flPS2SinCosFast(f32 *out, f32 x) {
    .set noreorder
    lwc1 $f0, gSinCosMinusPi
    c.le.s $f12, $f0
    bc1t L_wrap
    nop
    lwc1 $f0, gSinCosPi
    c.lt.s $f12, $f0
    bc1t L_fold
    nop
L_wrap:
    la $v1, gSinCosFold
    mfc1 $t0, $f12
    lqc2 vf6, 0x0($v1)
    qmtc2.ni $t0, vf4
    slt $t0, $zero, $t0
    ctc2.ni $t0, vi2
    vmulx.x vf7, vf4, vf6x
    vftoi0.x vf7, vf7
    vmtir vi1, vf7x
    viaddi vi3, vi0, -0x2
    viadd vi1, vi1, vi2
    viand vi1, vi1, vi3
    vmfir.x vf7, vi1
    vitof0.x vf7, vf7
    vmuly.x vf7, vf7, vf6y
    vsub.x vf7, vf4, vf7
    qmfc2.ni $t0, vf7
    mtc1 $t0, $f12
L_fold:
    la $a1, gSinCosSeries
    mtc1 $zero, $f0
    nop
    c.lt.s $f12, $f0
    li $v1, 0x3FC90FDB
    bc1f L_sub
    mtc1 $v1, $f0
    vnop
    add.s $f12, $f0, $f12
    j flPS2SinCosFastTail
    addi $a3, $zero, 0x1
    vnop
L_sub:
    sub.s $f12, $f0, $f12
    addu $a3, $zero, $zero
}

/* The second half of flPS2SinCosFast in File 2 (the sine polynomial); not called on its own. */
asm void flPS2SinCosFastTail(void) {
    .set noreorder
    mfc1 $t0, $f12
    nop
    qmtc2.ni $t0, vf6
    vmulx.x vf7, vf6, vf6x
    lqc2 vf5, 0x0($a1)
    vmulx.xyzw vf5, vf5, vf6x
    vmulaw.x ACC, vf6, vf0w
    vmulx.x vf8, vf7, vf7x
    vsub.zw vf6, vf0, vf0
    vmulx.x vf9, vf7, vf8x
    vmulx.x vf10, vf8, vf8x
    vmaddaw.x ACC, vf7, vf5w
    vmaddaz.x ACC, vf8, vf5z
    vmadday.x ACC, vf9, vf5y
    vmaddx.x vf6, vf10, vf5x
    vmul.x vf7, vf6, vf6
    vaddx.y vf6, vf0, vf6x
    vsubx.w vf7, vf0, vf7x
    vsqrt Q, vf7w
    bnez $a3, L_negative
    vwaitq
    vnop
    b L_store
    vaddq.x vf6, vf0, Q
    vnop
L_negative:
    vsubq.x vf6, vf0, Q
L_store:
    jr $ra
    sqc2 vf6, 0x0($a0)
}
#else
static asm void flPS2SinCosFast(f32 *out, f32 x) {
    .set noreorder
    lwc1 $f0, gSinCosMinusPi
    c.le.s $f12, $f0
    bc1t L_wrap
    nop
    lwc1 $f0, gSinCosPi
    c.lt.s $f12, $f0
    bc1t L_fold
    nop
L_wrap:
    la $v1, gSinCosFold
    mfc1 $t0, $f12
    lqc2 vf6, 0x0($v1)
    qmtc2.ni $t0, vf4
    slt $t0, $zero, $t0
    ctc2.ni $t0, vi2
    vmulx.x vf7, vf4, vf6x
    vftoi0.x vf7, vf7
    vmtir vi1, vf7x
    viaddi vi3, vi0, -0x2
    viadd vi1, vi1, vi2
    viand vi1, vi1, vi3
    vmfir.x vf7, vi1
    vitof0.x vf7, vf7
    vmuly.x vf7, vf7, vf6y
    vsub.x vf7, vf4, vf7
    qmfc2.ni $t0, vf7
    mtc1 $t0, $f12
L_fold:
    la $a1, gSinCosSeries
    mtc1 $zero, $f0
    nop
    c.lt.s $f12, $f0
    li $v1, 0x3FC90FDB
    bc1f L_sub
    mtc1 $v1, $f0
    vnop
    add.s $f12, $f0, $f12
    j L_poly
    addi $a3, $zero, 0x1
    vnop
L_sub:
    sub.s $f12, $f0, $f12
    addu $a3, $zero, $zero
L_poly:
    mfc1 $t0, $f12
    nop
    qmtc2.ni $t0, vf6
    vmulx.x vf7, vf6, vf6x
    lqc2 vf5, 0x0($a1)
    vmulx.xyzw vf5, vf5, vf6x
    vmulaw.x ACC, vf6, vf0w
    vmulx.x vf8, vf7, vf7x
    vsub.zw vf6, vf0, vf0
    vmulx.x vf9, vf7, vf8x
    vmulx.x vf10, vf8, vf8x
    vmaddaw.x ACC, vf7, vf5w
    vmaddaz.x ACC, vf8, vf5z
    vmadday.x ACC, vf9, vf5y
    vmaddx.x vf6, vf10, vf5x
    vmul.x vf7, vf6, vf6
    vaddx.y vf6, vf0, vf6x
    vsubx.w vf7, vf0, vf7x
    vsqrt Q, vf7w
    bnez $a3, L_negative
    vwaitq
    vnop
    b L_store
    vaddq.x vf6, vf0, Q
    vnop
L_negative:
    vsubq.x vf6, vf0, Q
L_store:
    jr $ra
    sqc2 vf6, 0x0($a0)
}
#endif
#endif

/* flSinCos: Capcom's low-level library, sin cos.
   Gives the sine and cosine of an angle through the fast VU0 routine.
   Both games. */
// src: MH1-SYM 0x00173620
void flSinCos(f32 *s, f32 *c, f32 x) {
    f32 sinCos[4];

    flPS2SinCosFast(sinCos, x);
    *s = sinCos[0];
    *c = sinCos[1];
}

/* clang-format off */
/* flmatInit: matrix maths, set up.
   m = the identity matrix.
   match: an asm function: the last store sits in the return's delay slot, which an asm block inside C cannot do.
   Both games. */
// src: MH2 0x002ECDD0
// src: MH1 0x00171CE0
asm void flmatInit(void *lpmat) {
    .set noreorder
    la v1, flPS2INITMATRIX
    lqc2 vf4, 0x0(v1)
    lqc2 vf5, 0x10(v1)
    lqc2 vf6, 0x20(v1)
    lqc2 vf7, 0x30(v1)
    sqc2 vf4, 0x0(a0)
    sqc2 vf5, 0x10(a0)
    sqc2 vf6, 0x20(a0)
    jr ra
    sqc2 vf7, 0x30(a0)
}

/* flmatInit33: matrix maths, set up 33.
   The 3x3 part of m becomes the identity; the translation stays.
   match: an asm function: the last store sits in the return's delay slot, which an asm block inside C cannot do.
   Both games. */
// src: MH2 0x002ECE00
// src: MH1 0x00171D10
asm void flmatInit33(void *lpmat) {
    .set noreorder
    la v1, flPS2INITMATRIX
    lqc2 vf4, 0x0(v1)
    lqc2 vf5, 0x10(v1)
    lqc2 vf6, 0x20(v1)
    lqc2 vf8, 0x0(a0)
    lqc2 vf9, 0x10(a0)
    lqc2 vf10, 0x20(a0)
    vadd.xyz vf8, vf0, vf4
    vadd.xyz vf9, vf0, vf5
    vadd.xyz vf10, vf0, vf6
    sqc2 vf8, 0x0(a0)
    sqc2 vf9, 0x10(a0)
    jr ra
    sqc2 vf10, 0x20(a0)
}

/* flmatMakeScale: matrix maths, make scale.
   m = a matrix that scales by x, y and z.
   match: an asm function: the last store sits in the return's delay slot, which an asm block inside C cannot do.
   Both games. */
// src: MH2 0x002ECE40
// src: MH1 0x00171D50
asm void flmatMakeScale(void *lpmat, f32 scale_x, f32 scale_y, f32 scale_z) {
    .set noreorder
    la v1, flPS2INITMATRIX
    mfc1 a2, f12
    mfc1 a3, f13
    mfc1 t0, f14
    lqc2 vf4, 0x0(v1)
    qmtc2.ni a2, vf8
    qmtc2.ni a3, vf9
    qmtc2.ni t0, vf10
    lqc2 vf5, 0x10(v1)
    lqc2 vf6, 0x20(v1)
    lqc2 vf7, 0x30(v1)
    vaddx.x vf4, vf0, vf8x
    vaddx.y vf5, vf0, vf9x
    vaddx.z vf6, vf0, vf10x
    sqc2 vf7, 0x30(a0)
    sqc2 vf4, 0x0(a0)
    sqc2 vf5, 0x10(a0)
    jr ra
    sqc2 vf6, 0x20(a0)
}

/* flmatMakeScale33: matrix maths, make scale 33.
   The 3x3 part of m becomes a scale by x, y and z; the translation stays.
   match: an asm function: the last store sits in the return's delay slot, which an asm block inside C cannot do.
   Both games. */
// src: MH2 0x002ECE90
// src: MH1 0x00171DA0
asm void flmatMakeScale33(void *lpmat, f32 scale_x, f32 scale_y, f32 scale_z) {
    .set noreorder
    la v1, flPS2INITMATRIX
    mfc1 a2, f12
    mfc1 a3, f13
    mfc1 t0, f14
    lqc2 vf4, 0x0(v1)
    qmtc2.ni a2, vf20
    qmtc2.ni a3, vf21
    qmtc2.ni t0, vf22
    lqc2 vf5, 0x10(v1)
    lqc2 vf6, 0x20(v1)
    lqc2 vf8, 0x0(a0)
    lqc2 vf9, 0x10(a0)
    lqc2 vf10, 0x20(a0)
    vaddx.x vf4, vf0, vf20x
    vaddx.y vf5, vf0, vf21x
    vaddx.z vf6, vf0, vf22x
    vaddx.w vf4, vf8, vf0x
    vaddx.w vf5, vf9, vf0x
    vaddx.w vf6, vf10, vf0x
    sqc2 vf4, 0x0(a0)
    sqc2 vf5, 0x10(a0)
    jr ra
    sqc2 vf6, 0x20(a0)
}

/* m = a matrix that moves by x, y and z.
   match: an asm function: the last store sits in the return's delay slot, which an asm block inside C cannot do.
   Both games. */
// src: MH2 0x002ECEF0
// src: MH1 0x00171E00
asm void flmatMakeTrans(void *lpmat, f32 trans_x, f32 trans_y, f32 trans_z) {
    .set noreorder
    la v1, flPS2INITMATRIX
    mfc1 a2, f12
    mfc1 a3, f13
    mfc1 t0, f14
    lqc2 vf7, 0x30(v1)
    qmtc2.ni a2, vf20
    qmtc2.ni a3, vf21
    qmtc2.ni t0, vf22
    lqc2 vf4, 0x0(v1)
    lqc2 vf5, 0x10(v1)
    lqc2 vf6, 0x20(v1)
    vaddx.x vf7, vf0, vf20x
    vaddx.y vf7, vf0, vf21x
    vaddx.z vf7, vf0, vf22x
    sqc2 vf4, 0x0(a0)
    sqc2 vf5, 0x10(a0)
    sqc2 vf6, 0x20(a0)
    jr ra
    sqc2 vf7, 0x30(a0)
}

/* clang-format on */

/* clang-format off */
/* The 3x3 part of m = m * (rotation by angle about x); the rotation's rows are (1, 0, 0), (0, c, s), (0, -s, c).
   Inlined into every rotation below.
   Both games. */
static inline void RotateX(f32 *m, f32 angle) {
    f32 sinCos[4];
    f32 s;
    f32 c;

    flPS2SinCosFast(sinCos, angle);
    s = sinCos[0];
    c = sinCos[1];
    asm {
        .set noreorder
        mfc1 a2, s
        mfc1 a3, c
        lqc2 vf4, 0x0(m)
        lqc2 vf5, 0x10(m)
        qmtc2.ni a2, vf20
        qmtc2.ni a3, vf21
        vadd.yz vf10, vf0, vf0
        vaddw.x vf10, vf0, vf0w
        vadd.x vf11, vf0, vf0
        vaddx.y vf11, vf0, vf21x
        vaddx.z vf11, vf0, vf20x
        vadd.x vf12, vf0, vf0
        vsubx.y vf12, vf0, vf20x
        vaddx.z vf12, vf0, vf21x
        lqc2 vf6, 0x20(m)
        vmulax.xyz ACC, vf10, vf4x
        vmadday.xyz ACC, vf11, vf4y
        vmaddz.xyz vf4, vf12, vf4z
        vmulax.xyz ACC, vf10, vf5x
        vmadday.xyz ACC, vf11, vf5y
        vmaddz.xyz vf5, vf12, vf5z
        vmulax.xyz ACC, vf10, vf6x
        vmadday.xyz ACC, vf11, vf6y
        vmaddz.xyz vf6, vf12, vf6z
        sqc2 vf4, 0x0(m)
        sqc2 vf5, 0x10(m)
        sqc2 vf6, 0x20(m)
    }
}

/* The 3x3 part of m = m * (rotation by angle about y); the rotation's rows are (c, 0, -s), (0, 1, 0), (s, 0, c).
   Inlined into every rotation below.
   Both games. */
static inline void RotateY(f32 *m, f32 angle) {
    f32 sinCos[4];
    f32 s;
    f32 c;

    flPS2SinCosFast(sinCos, angle);
    s = sinCos[0];
    c = sinCos[1];
    asm {
        .set noreorder
        mfc1 a2, s
        mfc1 a3, c
        lqc2 vf4, 0x0(m)
        lqc2 vf5, 0x10(m)
        qmtc2.ni a2, vf20
        qmtc2.ni a3, vf21
        vadd.xz vf11, vf0, vf0
        vaddw.y vf11, vf0, vf0w
        vadd.y vf10, vf0, vf0
        vaddx.x vf10, vf0, vf21x
        vsubx.z vf10, vf0, vf20x
        vadd.y vf12, vf0, vf0
        vaddx.x vf12, vf0, vf20x
        vaddx.z vf12, vf0, vf21x
        lqc2 vf6, 0x20(m)
        vmulax.xyz ACC, vf10, vf4x
        vmadday.xyz ACC, vf11, vf4y
        vmaddz.xyz vf4, vf12, vf4z
        vmulax.xyz ACC, vf10, vf5x
        vmadday.xyz ACC, vf11, vf5y
        vmaddz.xyz vf5, vf12, vf5z
        vmulax.xyz ACC, vf10, vf6x
        vmadday.xyz ACC, vf11, vf6y
        vmaddz.xyz vf6, vf12, vf6z
        sqc2 vf4, 0x0(m)
        sqc2 vf5, 0x10(m)
        sqc2 vf6, 0x20(m)
    }
}

/* The 3x3 part of m = m * (rotation by angle about z); the rotation's rows are (c, s, 0), (-s, c, 0), (0, 0, 1).
   Inlined into every rotation below.
   Both games. */
static inline void RotateZ(f32 *m, f32 angle) {
    f32 sinCos[4];
    f32 s;
    f32 c;

    flPS2SinCosFast(sinCos, angle);
    s = sinCos[0];
    c = sinCos[1];
    asm {
        .set noreorder
        mfc1 a2, s
        mfc1 a3, c
        lqc2 vf4, 0x0(m)
        lqc2 vf5, 0x10(m)
        qmtc2.ni a2, vf20
        qmtc2.ni a3, vf21
        vadd.z vf10, vf0, vf0
        vaddx.y vf10, vf0, vf20x
        vaddx.x vf10, vf0, vf21x
        vadd.z vf11, vf0, vf0
        vsubx.x vf11, vf0, vf20x
        vaddx.y vf11, vf0, vf21x
        vmr32.xyz vf12, vf0
        lqc2 vf6, 0x20(m)
        vmulax.xyz ACC, vf10, vf4x
        vmadday.xyz ACC, vf11, vf4y
        vmaddz.xyz vf4, vf12, vf4z
        vmulax.xyz ACC, vf10, vf5x
        vmadday.xyz ACC, vf11, vf5y
        vmaddz.xyz vf5, vf12, vf5z
        vmulax.xyz ACC, vf10, vf6x
        vmadday.xyz ACC, vf11, vf6y
        vmaddz.xyz vf6, vf12, vf6z
        sqc2 vf4, 0x0(m)
        sqc2 vf5, 0x10(m)
        sqc2 vf6, 0x20(m)
    }
}

/* clang-format on */

/* The 3x3 part of m = m * (rotation by angle about x).
   Both games. */
// src: MH2 0x002ECFF0
// src: MH1 0x00171F70
void flmatRotX33(void *lpmat, f32 angle) {
    RotateX(lpmat, angle);
}

/* The 3x3 part of m = m * (rotation by angle about y).
   Both games. */
// src: MH2 0x002ED090
// src: MH1 0x00172010
void flmatRotY33(void *lpmat, f32 angle) {
    RotateY(lpmat, angle);
}

/* The 3x3 part of m = m * (rotation by angle about z).
   Both games. */
// src: MH2 0x002ED130
// src: MH1 0x001720B0
void flmatRotZ33(void *lpmat, f32 angle) {
    RotateZ(lpmat, angle);
}

/* The rotation part of m becomes rotations about x, then y, then z.
   Both games. */
// src: MH2 0x002ED1C0
// src: MH1 0x00172140
void flmatSetXYZ33(void *lpmat, f32 x, f32 y, f32 z) {
    flmatInit33(lpmat);
    RotateX(lpmat, x);
    RotateY(lpmat, y);
    RotateZ(lpmat, z);
}

/* The rotation part of m becomes rotations about x, then z, then y.
   Both games. */
void flmatSetXZY33(void *lpmat, f32 x, f32 y, f32 z) {
    flmatInit33(lpmat);
    RotateX(lpmat, x);
    RotateZ(lpmat, z);
    RotateY(lpmat, y);
}

/* The rotation part of m becomes rotations about y, then x, then z.
   Both games. */
void flmatSetYXZ33(void *lpmat, f32 x, f32 y, f32 z) {
    flmatInit33(lpmat);
    RotateY(lpmat, y);
    RotateX(lpmat, x);
    RotateZ(lpmat, z);
}

/* The rotation part of m becomes rotations about z, then y, then x.
   Both games. */
// src: MH2 0x002ED390
// src: MH1 0x00172310
void flmatSetZYX33(void *lpmat, f32 x, f32 y, f32 z) {
    flmatInit33(lpmat);
    RotateZ(lpmat, z);
    RotateY(lpmat, y);
    RotateX(lpmat, x);
}

/* m rotated about x, then y, then z.
   Both games. */
// src: MH2 0x002ED560
// src: MH1 0x001724E0
void flmatRotXYZ33(void *lpmat, f32 x, f32 y, f32 z) {
    RotateX(lpmat, x);
    RotateY(lpmat, y);
    RotateZ(lpmat, z);
}

/* m rotated about x, then z, then y.
   Both games. */
// src: MH2 0x002ED6F0
void flmatRotXZY33(void *lpmat, f32 x, f32 y, f32 z) {
    RotateX(lpmat, x);
    RotateZ(lpmat, z);
    RotateY(lpmat, y);
}

/* m rotated about z, then y, then x.
   Both games. */
void flmatRotZYX33(void *lpmat, f32 x, f32 y, f32 z) {
    RotateZ(lpmat, z);
    RotateY(lpmat, y);
    RotateX(lpmat, x);
}

/* m rotated about z, then x, then y.
   Both games. */
// src: MH2 0x002EDA20
// src: MH1 0x00172670
void flmatRotZXY33(void *lpmat, f32 x, f32 y, f32 z) {
    RotateZ(lpmat, z);
    RotateX(lpmat, x);
    RotateY(lpmat, y);
}

/* flmatMakeLookAt: matrix maths, make look at.
   m = the view matrix of a camera at eye looking at target, with up as the up direction.
   Both games. */
// src: MH2 0x002EDBC0
// src: MH1 0x00172810
void flmatMakeLookAt(void *lpmat, const void *posi, const void *lptarget, const void *lpup) {
    f32 *m = lpmat;
    f32 *eye = (f32 *)posi;
    f32 *target = (f32 *)lptarget;
    f32 *up = (f32 *)lpup;
    f32 side[3];
    f32 upAxis[3];
    f32 back[3];
    Vec3f upDir;

    back[0] = eye[0] - target[0];
    back[1] = eye[1] - target[1];
    back[2] = eye[2] - target[2];
    upDir = *(Vec3f *)up;
    flvecNormalize(back);
    flvecNormalize(&upDir.x);
    flvecOuterProduct(side, &upDir.x, back);
    flvecNormalize(side);
    flvecOuterProduct(upAxis, back, side);
    m[3] = 0.0f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    m[15] = 1.0f;
    m[0] = side[0];
    m[4] = side[1];
    m[8] = side[2];
    m[1] = upAxis[0];
    m[5] = upAxis[1];
    m[9] = upAxis[2];
    m[2] = back[0];
    m[6] = back[1];
    m[10] = back[2];
    m[12] = -flvecInnerProduct(eye, side);
    m[13] = -flvecInnerProduct(eye, upAxis);
    m[14] = -flvecInnerProduct(eye, back);
}

/* clang-format off */
/* flmatTranspose33: matrix maths, transpose 33.
   Transposes the 3x3 part of m.
   match: an asm function: the last store sits in the return's delay slot, which an asm block inside C cannot do.
   Both games. */
// src: MH2 0x002EDD20
// src: MH1 0x001729E0
asm void flmatTranspose33(void *lpmat) {
    .set noreorder
    lqc2 vf8, 0x0(a0)
    lqc2 vf9, 0x10(a0)
    lqc2 vf10, 0x20(a0)
    vaddx.x vf4, vf0, vf8x
    vaddy.x vf5, vf0, vf8y
    vaddz.x vf6, vf0, vf8z
    vaddx.y vf4, vf0, vf9x
    vaddy.y vf5, vf0, vf9y
    vaddz.y vf6, vf0, vf9z
    vaddx.z vf4, vf0, vf10x
    vaddy.z vf5, vf0, vf10y
    vaddz.z vf6, vf0, vf10z
    vaddx.w vf4, vf8, vf0x
    vaddx.w vf5, vf9, vf0x
    vaddx.w vf6, vf10, vf0x
    sqc2 vf4, 0x0(a0)
    sqc2 vf5, 0x10(a0)
    jr ra
    sqc2 vf6, 0x20(a0)
}

/* flmatMul: matrix maths, mul.
   dst = lhs * rhs.
   Both games. */
// src: MH2 0x002EDD70
void flmatMul(void *lpdst, const void *lpsrc1, const void *lpsrc2) {
    asm {
        .set noreorder
        lqc2 vf4, 0x0(lpsrc2)
        lqc2 vf5, 0x10(lpsrc2)
        lqc2 vf6, 0x20(lpsrc2)
        lqc2 vf7, 0x30(lpsrc2)
        lqc2 vf8, 0x0(lpsrc1)
        lqc2 vf9, 0x10(lpsrc1)
        lqc2 vf10, 0x20(lpsrc1)
        lqc2 vf11, 0x30(lpsrc1)
        vmulax.xyzw ACC, vf4, vf8x
        vmadday.xyzw ACC, vf5, vf8y
        vmaddaz.xyzw ACC, vf6, vf8z
        vmaddw.xyzw vf8, vf7, vf8w
        vmulax.xyzw ACC, vf4, vf9x
        vmadday.xyzw ACC, vf5, vf9y
        vmaddaz.xyzw ACC, vf6, vf9z
        vmaddw.xyzw vf9, vf7, vf9w
        vmulax.xyzw ACC, vf4, vf10x
        vmadday.xyzw ACC, vf5, vf10y
        vmaddaz.xyzw ACC, vf6, vf10z
        vmaddw.xyzw vf10, vf7, vf10w
        vmulax.xyzw ACC, vf4, vf11x
        vmadday.xyzw ACC, vf5, vf11y
        vmaddaz.xyzw ACC, vf6, vf11z
        vmaddw.xyzw vf11, vf7, vf11w
        sqc2 vf8, 0x0(lpdst)
        sqc2 vf9, 0x10(lpdst)
        sqc2 vf10, 0x20(lpdst)
        sqc2 vf11, 0x30(lpdst)
    }
}

/* flmatMul2: matrix maths, mul 2.
   m = m * other.
   Both games. */
// src: MH2 0x002EDDF0
// src: MH1 0x00172AB0
void flmatMul2(void *lpsrc1andres, const void *lpsrc2) {
    asm {
        .set noreorder
        lqc2 vf4, 0x0(lpsrc2)
        lqc2 vf5, 0x10(lpsrc2)
        lqc2 vf6, 0x20(lpsrc2)
        lqc2 vf7, 0x30(lpsrc2)
        lqc2 vf8, 0x0(lpsrc1andres)
        lqc2 vf9, 0x10(lpsrc1andres)
        lqc2 vf10, 0x20(lpsrc1andres)
        lqc2 vf11, 0x30(lpsrc1andres)
        vmulax.xyzw ACC, vf4, vf8x
        vmadday.xyzw ACC, vf5, vf8y
        vmaddaz.xyzw ACC, vf6, vf8z
        vmaddw.xyzw vf8, vf7, vf8w
        vmulax.xyzw ACC, vf4, vf9x
        vmadday.xyzw ACC, vf5, vf9y
        vmaddaz.xyzw ACC, vf6, vf9z
        vmaddw.xyzw vf9, vf7, vf9w
        vmulax.xyzw ACC, vf4, vf10x
        vmadday.xyzw ACC, vf5, vf10y
        vmaddaz.xyzw ACC, vf6, vf10z
        vmaddw.xyzw vf10, vf7, vf10w
        vmulax.xyzw ACC, vf4, vf11x
        vmadday.xyzw ACC, vf5, vf11y
        vmaddaz.xyzw ACC, vf6, vf11z
        vmaddw.xyzw vf11, vf7, vf11w
        sqc2 vf8, 0x0(lpsrc1andres)
        sqc2 vf9, 0x10(lpsrc1andres)
        sqc2 vf10, 0x20(lpsrc1andres)
        sqc2 vf11, 0x30(lpsrc1andres)
    }
}

/* flmatMul33: matrix maths, mul 33.
   The 3x3 part of dst = lhs * rhs (3x3); the rest of dst stays.
   Both games. */
// src: MH2 0x002EDE70
// src: MH1 0x00172B30
void flmatMul33(void *lpdst, const void *lpsrc1, const void *lpsrc2) {
    asm {
        .set noreorder
        lqc2 vf4, 0x0(lpsrc2)
        lqc2 vf5, 0x10(lpsrc2)
        lqc2 vf6, 0x20(lpsrc2)
        lqc2 vf8, 0x0(lpsrc1)
        lqc2 vf9, 0x10(lpsrc1)
        lqc2 vf10, 0x20(lpsrc1)
        lqc2 vf11, 0x0(lpdst)
        lqc2 vf12, 0x10(lpdst)
        lqc2 vf13, 0x20(lpdst)
        vmulax.xyz ACC, vf4, vf8x
        vmadday.xyz ACC, vf5, vf8y
        vmaddz.xyz vf11, vf6, vf8z
        vmulax.xyz ACC, vf4, vf9x
        vmadday.xyz ACC, vf5, vf9y
        vmaddz.xyz vf12, vf6, vf9z
        vmulax.xyz ACC, vf4, vf10x
        vmadday.xyz ACC, vf5, vf10y
        vmaddz.xyz vf13, vf6, vf10z
        sqc2 vf11, 0x0(lpdst)
        sqc2 vf12, 0x10(lpdst)
        sqc2 vf13, 0x20(lpdst)
    }
}

/* flmatMul33_2: matrix maths, mul 33 2.
   The 3x3 part of m = m * other (3x3).
   Both games. */
// src: MH2 0x002EDED0
// src: MH1 0x00172B90
void flmatMul33_2(void *lpsrc1andres, const void *lpsrc2) {
    asm {
        .set noreorder
        lqc2 vf4, 0x0(lpsrc2)
        lqc2 vf5, 0x10(lpsrc2)
        lqc2 vf6, 0x20(lpsrc2)
        lqc2 vf8, 0x0(lpsrc1andres)
        lqc2 vf9, 0x10(lpsrc1andres)
        lqc2 vf10, 0x20(lpsrc1andres)
        vmulax.xyz ACC, vf4, vf8x
        vmadday.xyz ACC, vf5, vf8y
        vmaddz.xyz vf8, vf6, vf8z
        vmulax.xyz ACC, vf4, vf9x
        vmadday.xyz ACC, vf5, vf9y
        vmaddz.xyz vf9, vf6, vf9z
        vmulax.xyz ACC, vf4, vf10x
        vmadday.xyz ACC, vf5, vf10y
        vmaddz.xyz vf10, vf6, vf10z
        sqc2 vf8, 0x0(lpsrc1andres)
        sqc2 vf9, 0x10(lpsrc1andres)
        sqc2 vf10, 0x20(lpsrc1andres)
    }
}

/* flmatInvert: matrix maths, invert.
   dst = the inverse of src, a rotation with scale and translation: the 3x3 part transposed and divided by each
   row's squared length, the translation turned back through it.
   match: an asm function: the last store sits in the return's delay slot, which an asm block inside C cannot do.
   Both games. */
// src: MH2 0x002EDF20
// src: MH1 0x00172BE0
asm void flmatInvert(void *lpdst, const void *lpsrc) {
    .set noreorder
    la v1, flPS2INITMATRIX
    lqc2 vf8, 0x0(a1)
    lqc2 vf9, 0x10(a1)
    lqc2 vf10, 0x20(a1)
    lqc2 vf11, 0x30(a1)
    vmul.xyz vf1, vf8, vf8
    vaddy.x vf1, vf1, vf1y
    vaddz.x vf1, vf1, vf1z
    vrsqrt Q, vf0w, vf1x
    lqc2 vf4, 0x0(v1)
    lqc2 vf5, 0x10(v1)
    lqc2 vf6, 0x20(v1)
    lqc2 vf7, 0x30(v1)
    vmul.xyz vf2, vf9, vf9
    vaddy.x vf2, vf2, vf2y
    vaddz.x vf2, vf2, vf2z
    vmul.xyz vf3, vf10, vf10
    vaddy.x vf3, vf3, vf3y
    vaddz.x vf3, vf3, vf3z
    vsub.xyz vf21, vf0, vf11
    vwaitq
    vaddq.x vf20, vf0, Q
    vrsqrt Q, vf0w, vf2x
    vmulx.x vf4, vf20, vf8x
    vmuly.x vf5, vf20, vf8y
    vmulz.x vf6, vf20, vf8z
    vwaitq
    vaddq.y vf20, vf0, Q
    vrsqrt Q, vf0w, vf3x
    vmulx.y vf4, vf20, vf9x
    vmuly.y vf5, vf20, vf9y
    vmulz.y vf6, vf20, vf9z
    vwaitq
    vaddq.z vf20, vf0, Q
    vmulx.z vf4, vf20, vf10x
    vmuly.z vf5, vf20, vf10y
    vmulz.z vf6, vf20, vf10z
    vmulax.xyz ACC, vf4, vf21x
    vmadday.xyz ACC, vf5, vf21y
    vmaddz.xyz vf7, vf6, vf21z
    vmul.xyz vf4, vf4, vf20
    vmul.xyz vf5, vf5, vf20
    vmul.xyz vf6, vf6, vf20
    vmul.xyz vf7, vf7, vf20
    sqc2 vf4, 0x0(a0)
    sqc2 vf5, 0x10(a0)
    sqc2 vf6, 0x20(a0)
    jr ra
    sqc2 vf7, 0x30(a0)
}

/* flmatCopy: matrix maths, copy.
   dst = src, a whole matrix in four 128-bit moves.
   match: an asm function: the EE's 128-bit lq/sq, all four loads before the stores. Tried in C as one 64-byte struct
   copy (a loop), four 16-byte row copies through temporaries (they go through the stack) and four direct row copies
   (loads and stores interleave); none matched.
   Both games. */
// src: MH2 0x002EDFF0
// src: MH1 0x00172CB0
asm void flmatCopy(void *lpdst, const void *lpsrc) {
    .set noreorder
    lq a2, 0x0(a1)
    lq a3, 0x10(a1)
    lq t0, 0x20(a1)
    lq t1, 0x30(a1)
    sq a2, 0x0(a0)
    sq a3, 0x10(a0)
    sq t0, 0x20(a0)
    jr ra
    sq t1, 0x30(a0)
}

/* flmatBlend: matrix maths, blend.
   dst = first * weightFirst + second * weightSecond, its rotation made orthonormal again (rows 0 and 1 normalised,
   row 2 and then row 1 rebuilt from cross products).
   match: an asm function: the last store sits in the return's delay slot, which an asm block inside C cannot do.
   Both games. */
// src: MH2 0x002EE070
// src: MH1 0x00172D30
asm void flmatBlend(void *lpdst, const void *lpsrc1, const void *lpsrc2, f32 weight1, f32 weight2) {
    .set noreorder
    vmr32.xyzw vf6, vf0
    vmove.xyzw vf7, vf0
    vmr32.xyzw vf5, vf6
    vmr32.xyzw vf4, vf5
    mfc1 t0, f12
    nop
    qmtc2.ni t0, vf8
    mfc1 t0, f13
    nop
    qmtc2.ni t0, vf9
    lqc2 vf10, 0x0(a1)
    lqc2 vf11, 0x0(a2)
    lqc2 vf12, 0x10(a1)
    lqc2 vf13, 0x10(a2)
    lqc2 vf14, 0x30(a1)
    lqc2 vf15, 0x30(a2)
    vmulax.xyz ACC, vf10, vf8x
    vmaddx.xyz vf10, vf11, vf9x
    vmulax.xyz ACC, vf12, vf8x
    vmaddx.xyz vf12, vf13, vf9x
    vmulax.xyz ACC, vf14, vf8x
    vmaddx.xyz vf7, vf15, vf9x
    vmul.xyz vf4, vf10, vf10
    vaddy.x vf4, vf4, vf4y
    vaddz.x vf4, vf4, vf4z
    vrsqrt Q, vf0w, vf4x
    vwaitq
    vmulq.xyz vf4, vf10, Q
    vmul.xyz vf5, vf12, vf12
    vaddy.x vf5, vf5, vf5y
    vaddz.x vf5, vf5, vf5z
    vrsqrt Q, vf0w, vf5x
    vwaitq
    vmulq.xyz vf5, vf12, Q
    vopmula.xyz ACC, vf4, vf5
    vopmsub.xyz vf6, vf5, vf4
    vmul.xyz vf8, vf6, vf6
    vaddy.x vf8, vf8, vf8y
    vaddz.x vf8, vf8, vf8z
    vrsqrt Q, vf0w, vf8x
    vwaitq
    vmulq.xyz vf6, vf6, Q
    vopmula.xyz ACC, vf6, vf4
    vopmsub.xyz vf5, vf4, vf6
    sqc2 vf4, 0x0(a0)
    sqc2 vf5, 0x10(a0)
    sqc2 vf6, 0x20(a0)
    jr ra
    sqc2 vf7, 0x30(a0)
}

/* out = vec * (the 3x3 part of m): vec turned by m's rotation.
   match: an asm function: the original works out the temporary's address a second time (addiu) before copying the
   result out; written in C, the compiler reuses the first and drops that instruction (tried for each).
   Both games. */
// src: MH2 0x002EE140
// src: MH1 0x00172E00
asm void flvecApplyMat33(void *vertex_out, const void *vertex_in, const void *lpmat) {
    .set noreorder
    lwc1 f2, 0x0(a1)
    addiu sp, sp, -0x10
    lwc1 f1, 0x4(a1)
    addiu v1, sp, 0x0
    lwc1 f0, 0x8(a1)
    swc1 f2, 0x0(v1)
    swc1 f1, 0x4(v1)
    swc1 f0, 0x8(v1)
    lqc2 vf4, 0x0(v1)
    lqc2 vf5, 0x0(a2)
    lqc2 vf6, 0x10(a2)
    lqc2 vf7, 0x20(a2)
    vmulax.xyz ACC, vf5, vf4x
    vmadday.xyz ACC, vf6, vf4y
    vmaddz.xyz vf4, vf7, vf4z
    sqc2 vf4, 0x0(v1)
    addiu v1, sp, 0x0
    lwc1 f2, 0x0(v1)
    lwc1 f1, 0x4(v1)
    lwc1 f0, 0x8(v1)
    swc1 f2, 0x0(a0)
    swc1 f1, 0x4(a0)
    swc1 f0, 0x8(a0)
    jr ra
    addiu sp, sp, 0x10
}

/* vec = vec * (the 3x3 part of m).
   match: an asm function: the original works out the temporary's address a second time (addiu) before copying the
   result out; written in C, the compiler reuses the first and drops that instruction (tried for each).
   Both games. */
// src: MH2 0x002EE1B0
// src: MH1 0x00172E70
asm void flvecApplyMat33_2(void *lpvec, const void *lpmat) {
    .set noreorder
    lwc1 f2, 0x0(a0)
    addiu sp, sp, -0x10
    lwc1 f1, 0x4(a0)
    addiu v1, sp, 0x0
    lwc1 f0, 0x8(a0)
    swc1 f2, 0x0(v1)
    swc1 f1, 0x4(v1)
    swc1 f0, 0x8(v1)
    lqc2 vf4, 0x0(v1)
    lqc2 vf5, 0x0(a1)
    lqc2 vf6, 0x10(a1)
    lqc2 vf7, 0x20(a1)
    vmulax.xyz ACC, vf5, vf4x
    vmadday.xyz ACC, vf6, vf4y
    vmaddz.xyz vf4, vf7, vf4z
    sqc2 vf4, 0x0(v1)
    addiu v1, sp, 0x0
    lwc1 f2, 0x0(v1)
    lwc1 f1, 0x4(v1)
    lwc1 f0, 0x8(v1)
    swc1 f2, 0x0(a0)
    swc1 f1, 0x4(a0)
    swc1 f0, 0x8(a0)
    jr ra
    addiu sp, sp, 0x10
}

/* out (4 floats) = (vec, 1) * m, with x, y and z divided by w and out[3] keeping w: a point through a projection.
   match: an asm function: the original works out the temporary's address a second time (addiu) before copying the
   result out; written in C, the compiler reuses the first and drops that instruction (tried for each).
   Both games. */
// src: MH2 0x002EE320
// src: MH1 0x00172F60
asm void flvecApplyMatTrans(void *vertex_out, const void *vertex_in, const void *lpmat) {
    .set noreorder
    lwc1 f0, 0x0(a1)
    addiu sp, sp, -0x10
    lui v1, (0x3F800000 >> 16)
    addiu a3, sp, 0x0
    swc1 f0, 0x0(sp)
    lwc1 f0, 0x4(a1)
    swc1 f0, 0x4(sp)
    lwc1 f0, 0x8(a1)
    swc1 f0, 0x8(sp)
    sw v1, 0xC(sp)
    lqc2 vf4, 0x0(a3)
    lqc2 vf5, 0x0(a2)
    lqc2 vf6, 0x10(a2)
    lqc2 vf7, 0x20(a2)
    lqc2 vf8, 0x30(a2)
    vmulax.xyzw ACC, vf5, vf4x
    vmadday.xyzw ACC, vf6, vf4y
    vmaddaz.xyzw ACC, vf7, vf4z
    vmaddw.xyzw vf4, vf8, vf4w
    vdiv Q, vf0w, vf4w
    vwaitq
    vmulq.xyz vf4, vf4, Q
    sqc2 vf4, 0x0(a3)
    addiu v1, sp, 0x0
    lwc1 f3, 0x0(v1)
    lwc1 f2, 0x4(v1)
    lwc1 f1, 0x8(v1)
    lwc1 f0, 0xC(v1)
    swc1 f3, 0x0(a0)
    swc1 f2, 0x4(a0)
    swc1 f1, 0x8(a0)
    swc1 f0, 0xC(a0)
    jr ra
    addiu sp, sp, 0x10
}

/* clang-format on */

/* vec turned by angle about the x axis.
   Both games. */
// src: MH2 0x002EE3B0
// src: MH1 0x00172FF0
void flvecRotX(void *lpvec, f32 angle) {
    f32 *vec = lpvec;
    f32 s;
    f32 c;
    Vec3f orig;

    orig = *(Vec3f *)vec;
    flSinCos(&s, &c, angle);
    vec[1] = c * orig.y - s * orig.z;
    vec[2] = s * orig.y + c * orig.z;
}

/* vec turned by angle about the y axis.
   Both games. */
// src: MH2 0x002EE430
// src: MH1 0x00173070
void flvecRotY(void *lpvec, f32 angle) {
    f32 *vec = lpvec;
    f32 s;
    f32 c;
    Vec3f orig;

    orig = *(Vec3f *)vec;
    flSinCos(&s, &c, angle);
    vec[0] = c * orig.x + s * orig.z;
    vec[2] = -s * orig.x + c * orig.z;
}

/* vec turned by angle about the z axis.
   Both games. */
// src: MH2 0x002EE4B0
void flvecRotZ(f32 *vec, f32 angle) {
    f32 s;
    f32 c;
    Vec3f orig;

    orig = *(Vec3f *)vec;
    flSinCos(&s, &c, angle);
    vec[0] = c * orig.x - s * orig.y;
    vec[1] = s * orig.x + c * orig.y;
}

/* clang-format off */
/* The length of vec.
   Both games. */
// src: MH2 0x002EE530
// src: MH1 0x001730F0
f32 flvecCalcLength(const void *lpvec) {
    f32 *vec = (f32 *)lpvec;
    f32 tmp[4];
    f32 *p = tmp;
    f32 length;

    *(Vec3f *)p = *(Vec3f *)vec;
    asm {
        .set noreorder
        lqc2 vf4, 0x0(p)
        vmul.xyz vf4, vf4, vf4
        vaddy.x vf4, vf4, vf4y
        vaddz.x vf4, vf4, vf4z
        vsqrt Q, vf4x
        vwaitq
        vaddq.x vf4, vf0, Q
        qmfc2.ni v0, vf4
        mtc1 v0, length
    }
    return length;
}

/* The distance between from and to.
   Both games. */
// src: MH2 0x002EE580
// src: MH1 0x00173140
f32 flvecCalcDistance(const void *lpvec1, const void *lpvec2) {
    f32 *from = (f32 *)lpvec1;
    f32 *to = (f32 *)lpvec2;
    f32 tmpFrom[4];
    f32 tmpTo[4];
    f32 *p = tmpFrom;
    f32 *q = tmpTo;
    f32 distance;

    *(Vec3f *)p = *(Vec3f *)from;
    *(Vec3f *)q = *(Vec3f *)to;
    asm {
        .set noreorder
        lqc2 vf4, 0x0(p)
        lqc2 vf5, 0x0(q)
        vsub.xyz vf4, vf4, vf5
        vmul.xyz vf4, vf4, vf4
        vaddy.x vf4, vf4, vf4y
        vaddz.x vf4, vf4, vf4z
        vsqrt Q, vf4x
        vwaitq
        vaddq.x vf4, vf0, Q
        qmfc2.ni v1, vf4
        mtc1 v1, distance
    }
    return distance;
}

/* flvecNormalize: vector maths, normalize.
   vec = vec / its length.
   match: an asm function: the original works out the temporary's address a second time (addiu) before copying the
   result out; written in C, the compiler reuses the first and drops that instruction (tried for each).
   Both games. */
// src: MH2 0x002EE5F0
// src: MH1 0x001731B0
asm void flvecNormalize(void *lpvec) {
    .set noreorder
    lwc1 f2, 0x0(a0)
    addiu sp, sp, -0x10
    lwc1 f1, 0x4(a0)
    addiu v1, sp, 0x0
    lwc1 f0, 0x8(a0)
    swc1 f2, 0x0(v1)
    swc1 f1, 0x4(v1)
    swc1 f0, 0x8(v1)
    lqc2 vf4, 0x0(v1)
    vmul.xyz vf5, vf4, vf4
    vaddy.x vf5, vf5, vf5y
    vaddz.x vf5, vf5, vf5z
    vrsqrt Q, vf0w, vf5x
    vwaitq
    vmulq.xyz vf4, vf4, Q
    sqc2 vf4, 0x0(v1)
    addiu v1, sp, 0x0
    lwc1 f2, 0x0(v1)
    lwc1 f1, 0x4(v1)
    lwc1 f0, 0x8(v1)
    swc1 f2, 0x0(a0)
    swc1 f1, 0x4(a0)
    swc1 f0, 0x8(a0)
    jr ra
    addiu sp, sp, 0x10
}

/* flvecInnerProduct: vector maths, inner product.
   The dot product of lhs and rhs (three components).
   Both games. */
// src: MH2 0x002EE660
// src: MH1 0x00173220
f32 flvecInnerProduct(const void *lpvec1, const void *lpvec2) {
    f32 *lhs = (f32 *)lpvec1;
    f32 *rhs = (f32 *)lpvec2;
    f32 tmpLhs[4];
    f32 tmpRhs[4];
    f32 *p = tmpLhs;
    f32 *q = tmpRhs;
    f32 dot;

    *(Vec3f *)p = *(Vec3f *)lhs;
    *(Vec3f *)q = *(Vec3f *)rhs;
    asm {
        .set noreorder
        lqc2 vf4, 0x0(p)
        lqc2 vf5, 0x0(q)
        vmul.xyz vf4, vf4, vf5
        vaddy.x vf4, vf4, vf4y
        vaddz.x vf4, vf4, vf4z
        qmfc2.ni v1, vf4
        mtc1 v1, dot
    }
    return dot;
}

/* flvecOuterProduct: vector maths, outer product.
   out = the cross product lhs x rhs.
   match: an asm function: the original works out the temporary's address a second time (addiu) before copying the
   result out; written in C, the compiler reuses the first and drops that instruction (tried for each).
   Both games. */
// src: MH2 0x002EE6C0
// src: MH1 0x00173280
asm void flvecOuterProduct(void *lpdst, const void *lpvec1, const void *lpvec2) {
    .set noreorder
    lwc1 f2, 0x0(a1)
    addiu sp, sp, -0x20
    lwc1 f1, 0x4(a1)
    addiu a3, sp, 0x10
    lwc1 f0, 0x8(a1)
    addiu v1, sp, 0x0
    swc1 f2, 0x0(a3)
    swc1 f1, 0x4(a3)
    swc1 f0, 0x8(a3)
    lwc1 f2, 0x0(a2)
    lwc1 f1, 0x4(a2)
    lwc1 f0, 0x8(a2)
    swc1 f2, 0x0(v1)
    swc1 f1, 0x4(v1)
    swc1 f0, 0x8(v1)
    lqc2 vf4, 0x0(a3)
    lqc2 vf5, 0x0(v1)
    vopmula.xyz ACC, vf4, vf5
    vopmsub.xyz vf6, vf5, vf4
    sqc2 vf6, 0x0(a3)
    addiu v1, sp, 0x10
    lwc1 f2, 0x0(v1)
    lwc1 f1, 0x4(v1)
    lwc1 f0, 0x8(v1)
    swc1 f2, 0x0(a0)
    swc1 f1, 0x4(a0)
    swc1 f0, 0x8(a0)
    jr ra
    addiu sp, sp, 0x20
}

/* flSqrt: Capcom's low-level library, sqrt.
   The square root of x, on VU0.
   Both games. */
// src: MH2 0x002EEAD0
// src: MH1 0x00173680
f32 flSqrt(f32 x) {
    f32 root;

    asm {
        .set noreorder
        mfc1 t0, x
        nop
        qmtc2.ni t0, vf4
        vsqrt Q, vf4x
        vwaitq
        vaddq.x vf4, vf0, Q
        qmfc2.ni t0, vf4
        mtc1 t0, root
    }
    return root;
}
/* clang-format on */

/* m = the rotation matrix of quaternion quat (x, y, z, w); quat need not be unit length (a zero quat gives the
   identity matrix).
   Both games. */
// src: MH2 0x002EEB00
// src: MH1-SYM 0x001736B0
void flQuatCnv(const f32 *lpquat, void *lpmat) {
    const f32 *quat = lpquat;
    f32 (*m)[4] = lpmat;
    f32 normSq = quat[0] * quat[0] + quat[1] * quat[1] + quat[2] * quat[2] + quat[3] * quat[3];
    f32 scale;
    f32 xx, yy, zz, xy, xz, yz, wx, wy, wz;

    scale = (normSq > 0.0f) ? 2.0f / normSq : 0.0f;
    xx = scale * (quat[0] * quat[0]);
    xy = scale * (quat[0] * quat[1]);
    xz = scale * (quat[0] * quat[2]);
    wx = scale * (quat[3] * quat[0]);
    yy = scale * (quat[1] * quat[1]);
    yz = scale * (quat[1] * quat[2]);
    wy = scale * (quat[3] * quat[1]);
    wz = scale * (quat[3] * quat[2]);
    zz = scale * (quat[2] * quat[2]);
    m[0][0] = 1.0f - (yy + zz);
    m[0][1] = xy + wz;
    m[0][2] = xz - wy;
    m[1][0] = xy - wz;
    m[1][1] = 1.0f - (xx + zz);
    m[1][2] = yz + wx;
    m[2][0] = xz + wy;
    m[2][1] = yz - wx;
    m[2][2] = 1.0f - (xx + yy);
    m[0][3] = m[1][3] = m[2][3] = 0.0f;
    m[3][0] = m[3][1] = m[3][2] = 0.0f;
    m[3][3] = 1.0f;
}

/* out = a * b, quaternions (x, y, z, w): the turn b followed by a.
   Both games. */
void flQuatMul(const f32 *a, const f32 *b, f32 *out) {
    out[3] = a[3] * b[3] - a[0] * b[0] - a[1] * b[1] - a[2] * b[2];
    out[0] = a[3] * b[0] + a[0] * b[3] + a[1] * b[2] - a[2] * b[1];
    out[1] = a[3] * b[1] + a[1] * b[3] + a[2] * b[0] - a[0] * b[2];
    out[2] = a[3] * b[2] + a[2] * b[3] + a[0] * b[1] - a[1] * b[0];
}

#ifndef VERSION_F2
#undef D_00239CD8
u32 D_00239CD8[2] = {
    0xC0490FDBU, 0x3FC90FDBU,
};
#endif

/* BOTH GAMES | engine > drawing > projection.c */
/* The projection: a perspective matrix into one of the scratchpad's matrix slots, then the
   matrices the renderer derives from it. */
#ifdef VERSION_F2   /* File 2's names for these */
#define D_00277220 flACRVIEWPORT
#endif
#ifdef VERSION_F2   /* File 2's names for these */
#define D_0023BA4C flViewportDX
#define func_00196C20 flPS2SendRenderState_SCISSOR
#endif
#include "common.h"
#include "ps2mem.h"
#include "system.h"
#include "vu0.h"




extern Mat44 flPS2CLIPPROJ;
extern f32 flViewportLY;
extern f32 flViewportLX;
extern f32 flViewportDH;
extern f32 flViewportDW;
extern Mat44 flPS2VIEWPROJ;
extern Mat44 D_002771E0;
extern Mat44 D_00277220;
extern Mat44 flPS2VIEWPORT;
extern f32 flViewportCY;
extern f32 flViewportCX;
extern f32 flViewportDY;
extern f32 D_0023BA4C;
extern s32 flHeight;          /* frame buffer height */
extern s32 flWidth;          /* frame buffer width */
s32 func_00196C20(s32 x, s32 y, s32 w, s32 h, s32 ctx);

/* A perspective matrix (fov in radians, aspect = width / height). */
// src: MH1 0x00171660
void flmatMakeProjection(void *lpmat, f32 a, f32 b, f32 fov, f32 aspect) {
    Mat44 *m = lpmat;
    f32 c;
    f32 s;

    fov *= 0.5f;
    flSinCos(&s, &c, fov);
    flmatInit(m);
    m->m[0][0] = c / s / aspect;
    m->m[1][1] = c / s;
    m->m[2][2] = -(a + b) / (a - b);
    m->m[2][3] = -1.0f;
    m->m[3][2] = -(2.0f * a * b) / (a - b);
    m->m[3][3] = 0;
}

/* The projection scaled to the screen. */
// src: MH1 0x00171730
void flPS2MakeClipProjection(void *m) {
    flmatCopy(&flPS2CLIPPROJ, m);
    flPS2CLIPPROJ.m[0][0] = 2.0f * flPS2CLIPPROJ.m[0][0] / (flViewportLX / (0.5f * flViewportDW));
    flPS2CLIPPROJ.m[1][1] = 2.0f * flPS2CLIPPROJ.m[1][1] / (flViewportLY / (0.5f * flViewportDH));
}

/* Builds the projection matrix for a slot, with its clip version, from the near and far planes, field of view and
   aspect ratio. */
void flmatrMakeProjection(s32 slot, f32 a, f32 b, f32 fov, f32 aspect) {
    Mat44 *m = &((Mat44 *)PS2_SPR(0x70003700))[slot];

    flmatMakeProjection(m, a, b, fov, aspect);
    flPS2MakeClipProjection(m);
    flmatMul(&flPS2VIEWPROJ, PS2_SPR(0x70003F00), PS2_SPR(0x70003F80));
    flmatMul(&D_002771E0, PS2_SPR(0x70003F00), &D_00277220);
}

/* The viewport: screen matrices for (x, y, w, h) and depths zn..zf. */
/* match: the matrix is used through the parameter itself; a typed local copy of it changes the register order. */
void flmatMakeViewport(void *m, s32 x, s32 y, s32 w, s32 h, f32 zn, f32 zf) {
    s32 hw = w / 2;
    f32 fw;
    f32 fh;
    f32 dz;
    f32 fx;
    f32 fy;

    fw = hw;
    fh = h / 2;
    flmatInit(&D_00277220);
    D_00277220.m[0][0] = fw;
    D_00277220.m[1][1] = -fh;
    D_00277220.m[3][2] = zn;
    dz = zf - zn;
    D_00277220.m[3][3] = 1.0f;
    D_00277220.m[2][2] = dz;
    D_00277220.m[3][0] = (f32)x + fw;
    D_00277220.m[3][1] = (f32)y + fh;
    if (flPs2State.field == 0) {
        y /= 2;
        h /= 2;
    }
    fw = hw;
    fh = h / 2;
    flmatInit(m);
    fx = x;
    fy = y;
    ((Mat44 *)m)->m[0][0] = fw;
    ((Mat44 *)m)->m[1][1] = -fh;
    ((Mat44 *)m)->m[2][2] = dz;
    ((Mat44 *)m)->m[3][0] = fx + fw;
    ((Mat44 *)m)->m[3][1] = fy + fh;
    ((Mat44 *)m)->m[3][3] = 1.0f;
    ((Mat44 *)m)->m[2][2] *= 0.5f * -flPs2State.zMax;
    ((Mat44 *)m)->m[3][0] += 2048 - (flWidth >> 1);
    ((Mat44 *)m)->m[3][1] += 2048 - (flHeight >> 1);
    ((Mat44 *)m)->m[3][2] = 0.5f * flPs2State.zMax;
    flViewportCX = ((Mat44 *)m)->m[3][0];
    flViewportCY = ((Mat44 *)m)->m[3][1];
    D_0023BA4C = fx;
    flViewportDY = fy;
    flViewportDW = w;
    flViewportDH = h;
    flViewportLX = 2048.0f - flViewportCX;
    if (flViewportLX < 0.0f) {
        flViewportLX *= -1.0f;
    }
    flViewportLX = 2048.0f - flViewportLX;
    flViewportLY = 2048.0f - flViewportCY;
    if (flViewportLY < 0.0f) {
        flViewportLY *= -1.0f;
    }
    flViewportLY = 2048.0f - flViewportLY;
    flPS2MakeClipViewport(0, 0, flViewportLX, flViewportLY, zn, zf);
}

/* A viewport in matrix slot `slot` (and the GS scissor for it). */
void flmatrMakeViewport(s32 slot, s32 x, s32 y, s32 w, s32 h, f32 zn, f32 zf) {
    flmatMakeViewport(&((Mat44 *)PS2_SPR(0x70003700))[slot], x, y, w, h, zn, zf);
    flPS2MakeClipProjection(PS2_SPR(0x70003F00));
    flmatMul(&flPS2VIEWPROJ, PS2_SPR(0x70003F00), PS2_SPR(0x70003F80));
    flmatMul(&D_002771E0, PS2_SPR(0x70003F00), &D_00277220);
    if (flPs2State.field == 0) {
        y /= 2;
        h /= 2;
    }
    func_00196C20(x, y, w, h, 2);
}

/* Inverts a rotation + translation matrix in place. */
void invert_rigid_transform(Mat44 *m) {
    Vec3 t;

    t.x = -m->m[3][0];
    t.y = -m->m[3][1];
    t.z = -m->m[3][2];
    flmatTranspose33(m);
    flvecApplyMat33(m->m[3], &t, m);
}

/* Moves a matrix by (x, y, z). */
void add_matrix_translation_xyz(Mat44 *m, f32 x, f32 y, f32 z) {
    m->m[3][0] += x;
    m->m[3][1] += y;
    m->m[3][2] += z;
}

/* Moves a matrix by v. */
// src: MH1 0x00171EA0
void flmatAddTrans2(void *lpmat, const void *trans) {
    Mat44 *m = lpmat;
    const f32 *v = trans;

    m->m[3][0] += v[0];
    m->m[3][1] += v[1];
    m->m[3][2] += v[2];
}

/* Sets the translation row. */
// src: MH1 0x00171E90
void flmatSetTrans(void *lpmat, f32 x, f32 y, f32 z) {
    f32 *m = lpmat;

    m[12] = x;
    m[13] = y;
    m[14] = z;
}

/* A matrix's translation row. */
// src: MH1 0x00171EE0
void flmatGetTrans(void *trans, const void *lpmat) {
    f32 *out = trans;
    const Mat44 *m = lpmat;

    out[0] = m->m[3][0];
    out[1] = m->m[3][1];
    out[2] = m->m[3][2];
}

/* Copies a matrix's 3x3 part. */
// src: MH1-SYM 0x00172CE0
void flmatCopy33(void *lpdst, const void *lpsrc) {
    Mat44 *dst = lpdst;
    const Mat44 *src = lpsrc;

    dst->m[0][0] = src->m[0][0];
    dst->m[0][1] = src->m[0][1];
    dst->m[0][2] = src->m[0][2];
    dst->m[1][0] = src->m[1][0];
    dst->m[1][1] = src->m[1][1];
    dst->m[1][2] = src->m[1][2];
    dst->m[2][0] = src->m[2][0];
    dst->m[2][1] = src->m[2][1];
    dst->m[2][2] = src->m[2][2];
}

/* The three axis words of a vector, for copying into aligned stack quadwords. */
typedef struct {
    f32 x, y, z;
} BasisAxis;

/* clang-format off */
/* Builds an orthonormal 4x4 basis matrix: row 0 is a normalised, row 2 is a x b normalised, and row 1 completes the
   basis.
   match: VU0 vector instructions and four distinct float-register stores for the homogeneous column (in C the compiler
   merges the three 0.0f stores into one register or integer zero stores). */
void Mat_BuildBasisXY(void *lpmat, const void *a, const void *b) {
    register void *m = lpmat;
    f32 x[4];
    f32 y[4];
    register f32 *px = x;
    register f32 *py = y;

    *(BasisAxis *)px = *(const BasisAxis *)a;
    *(BasisAxis *)py = *(const BasisAxis *)b;
    asm {
        .set noreorder
        lqc2 vf4, 0x0(px)
        lqc2 vf5, 0x0(py)
        vmul.xyz vf10, vf4, vf4
        vaddy.x vf10, vf10, vf10y
        vaddz.x vf10, vf10, vf10z
        vrsqrt Q, vf0w, vf10x
        vwaitq
        vmulq.xyz vf4, vf4, Q
        vmul.xyz vf10, vf5, vf5
        vaddy.x vf10, vf10, vf10y
        vaddz.x vf10, vf10, vf10z
        vrsqrt Q, vf0w, vf10x
        vwaitq
        vmulq.xyz vf5, vf5, Q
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
        sqc2 vf4, 0x0(m)
        sqc2 vf5, 0x10(m)
        sqc2 vf6, 0x20(m)
        mtc1 zero, f3
        lui v1, 0x3F80
        mtc1 zero, f2
        mtc1 zero, f1
        swc1 f3, 0xC(m)
        swc1 f2, 0x1C(m)
        mtc1 v1, f0
        nop
        swc1 f1, 0x2C(m)
        swc1 f0, 0x3C(m)
    }
}

/* Builds an orthonormal 4x4 basis matrix: row 0 is a normalised, row 1 is b x a normalised, and row 2 completes the
   basis.
   match: VU0 vector instructions and four distinct float-register stores for the homogeneous column. */
void Mat_BuildBasisXZ(void *lpmat, const void *a, const void *b) {
    register void *m = lpmat;
    f32 x[4];
    f32 y[4];
    register f32 *px = x;
    register f32 *py = y;

    *(BasisAxis *)px = *(const BasisAxis *)a;
    *(BasisAxis *)py = *(const BasisAxis *)b;
    asm {
        .set noreorder
        lqc2 vf4, 0x0(px)
        lqc2 vf5, 0x0(py)
        vmul.xyz vf10, vf4, vf4
        vaddy.x vf10, vf10, vf10y
        vaddz.x vf10, vf10, vf10z
        vrsqrt Q, vf0w, vf10x
        vwaitq
        vmulq.xyz vf4, vf4, Q
        vmul.xyz vf10, vf5, vf5
        vaddy.x vf10, vf10, vf10y
        vaddz.x vf10, vf10, vf10z
        vrsqrt Q, vf0w, vf10x
        vwaitq
        vmulq.xyz vf5, vf5, Q
        vopmula.xyz ACC, vf5, vf4
        vopmsub.xyz vf5, vf4, vf5
        vmul.xyz vf8, vf5, vf5
        vaddy.x vf8, vf8, vf8y
        vaddz.x vf8, vf8, vf8z
        vrsqrt Q, vf0w, vf8x
        vwaitq
        vmulq.xyz vf5, vf5, Q
        vopmula.xyz ACC, vf4, vf5
        vopmsub.xyz vf6, vf5, vf4
        sqc2 vf4, 0x0(m)
        sqc2 vf5, 0x10(m)
        sqc2 vf6, 0x20(m)
        mtc1 zero, f3
        lui v1, 0x3F80
        mtc1 zero, f2
        mtc1 zero, f1
        swc1 f3, 0xC(m)
        swc1 f2, 0x1C(m)
        mtc1 v1, f0
        nop
        swc1 f1, 0x2C(m)
        swc1 f0, 0x3C(m)
    }
}

/* Builds an orthonormal 4x4 basis matrix: row 1 is a normalised, row 0 is a x b normalised, and row 2 completes the
   basis.
   match: VU0 vector instructions and four distinct float-register stores for the homogeneous column. */
void Mat_BuildBasisYZ(void *lpmat, const void *a, const void *b) {
    register void *m = lpmat;
    f32 x[4];
    f32 y[4];
    register f32 *px = x;
    register f32 *py = y;

    *(BasisAxis *)px = *(const BasisAxis *)a;
    *(BasisAxis *)py = *(const BasisAxis *)b;
    asm {
        .set noreorder
        lqc2 vf4, 0x0(py)
        lqc2 vf5, 0x0(px)
        vmul.xyz vf10, vf4, vf4
        vaddy.x vf10, vf10, vf10y
        vaddz.x vf10, vf10, vf10z
        vrsqrt Q, vf0w, vf10x
        vwaitq
        vmulq.xyz vf4, vf4, Q
        vmul.xyz vf10, vf5, vf5
        vaddy.x vf10, vf10, vf10y
        vaddz.x vf10, vf10, vf10z
        vrsqrt Q, vf0w, vf10x
        vwaitq
        vmulq.xyz vf5, vf5, Q
        vopmula.xyz ACC, vf5, vf4
        vopmsub.xyz vf4, vf4, vf5
        vmul.xyz vf8, vf4, vf4
        vaddy.x vf8, vf8, vf8y
        vaddz.x vf8, vf8, vf8z
        vrsqrt Q, vf0w, vf8x
        vwaitq
        vmulq.xyz vf4, vf4, Q
        vopmula.xyz ACC, vf4, vf5
        vopmsub.xyz vf6, vf5, vf4
        sqc2 vf4, 0x0(m)
        sqc2 vf5, 0x10(m)
        sqc2 vf6, 0x20(m)
        mtc1 zero, f3
        lui v1, 0x3F80
        mtc1 zero, f2
        mtc1 zero, f1
        swc1 f3, 0xC(m)
        swc1 f2, 0x1C(m)
        mtc1 v1, f0
        nop
        swc1 f1, 0x2C(m)
        swc1 f0, 0x3C(m)
    }
}

/* Builds an orthonormal 4x4 basis matrix: row 2 is dir normalised, row 0 is up x dir normalised, and row 1 completes
   the basis.
   match: VU0 vector instructions and four distinct float-register stores for the homogeneous column. */
void Mat_BuildBasisZY(void *lpmat, const void *dir, const void *up) {
    register void *m = lpmat;
    f32 x[4];
    f32 y[4];
    register f32 *px = x;
    register f32 *py = y;

    *(BasisAxis *)px = *(const BasisAxis *)dir;
    *(BasisAxis *)py = *(const BasisAxis *)up;
    asm {
        .set noreorder
        lqc2 vf4, 0x0(py)
        lqc2 vf6, 0x0(px)
        vmul.xyz vf10, vf4, vf4
        vaddy.x vf10, vf10, vf10y
        vaddz.x vf10, vf10, vf10z
        vrsqrt Q, vf0w, vf10x
        vwaitq
        vmulq.xyz vf4, vf4, Q
        vmul.xyz vf10, vf6, vf6
        vaddy.x vf10, vf10, vf10y
        vaddz.x vf10, vf10, vf10z
        vrsqrt Q, vf0w, vf10x
        vwaitq
        vmulq.xyz vf6, vf6, Q
        vopmula.xyz ACC, vf4, vf6
        vopmsub.xyz vf4, vf6, vf4
        vmul.xyz vf8, vf4, vf4
        vaddy.x vf8, vf8, vf8y
        vaddz.x vf8, vf8, vf8z
        vrsqrt Q, vf0w, vf8x
        vwaitq
        vmulq.xyz vf4, vf4, Q
        vopmula.xyz ACC, vf6, vf4
        vopmsub.xyz vf5, vf4, vf6
        sqc2 vf4, 0x0(m)
        sqc2 vf5, 0x10(m)
        sqc2 vf6, 0x20(m)
        mtc1 zero, f3
        lui v1, 0x3F80
        mtc1 zero, f2
        mtc1 zero, f1
        swc1 f3, 0xC(m)
        swc1 f2, 0x1C(m)
        mtc1 v1, f0
        nop
        swc1 f1, 0x2C(m)
        swc1 f0, 0x3C(m)
    }
}
/* clang-format on */

/* clang-format off */
/* Every component of the 4x4 matrix m times s (VU0). */
asm void scale_all_matrix_components_in_place(void *m, f32 s) {
    .set noreorder
    mfc1 a2, f12
    lqc2 vf4, 0x0(a0)
    lqc2 vf5, 0x10(a0)
    lqc2 vf6, 0x20(a0)
    qmtc2.ni a2, vf20
    lqc2 vf7, 0x30(a0)
    vnop
    vnop
    vmulx.xyzw vf4, vf4, vf20x
    vmulx.xyzw vf5, vf5, vf20x
    vmulx.xyzw vf6, vf6, vf20x
    vmulx.xyzw vf7, vf7, vf20x
    sqc2 vf4, 0x0(a0)
    sqc2 vf5, 0x10(a0)
    sqc2 vf6, 0x20(a0)
    jr ra
    sqc2 vf7, 0x30(a0)
}
/* clang-format on */

/* clang-format off */
/* The 3x3 part of m times s (VU0). */
asm void flmatScale33(void *m, f32 s) {
    .set noreorder
    mfc1 a2, f12
    lqc2 vf4, 0x0(a0)
    lqc2 vf5, 0x10(a0)
    lqc2 vf6, 0x20(a0)
    qmtc2.ni a2, vf20
    vmulx.xyz vf4, vf4, vf20x
    vmulx.xyz vf5, vf5, vf20x
    vmulx.xyz vf6, vf6, vf20x
    sqc2 vf4, 0x0(a0)
    sqc2 vf5, 0x10(a0)
    jr ra
    sqc2 vf6, 0x20(a0)
}
/* clang-format on */

/* Scales m by (x, y, z). */
// src: MH1 0x00171E50
void flmatScaleFactor33(void *m, f32 x, f32 y, f32 z) {
    Mat44 s;

    flmatMakeScale33(&s, x, y, z);
    flmatMul33_2(m, &s);
}

/* v on screen: through the world-to-view (scratchpad 0x3700), view-to-screen (0x3F40) and
   D_002771E0 matrices. */
void flvecrRotTransPers(void *out, const void *v) {
    Mat44 m;

    flmatMul(&m, PS2_SPR(0x70003700), PS2_SPR(0x70003F40));
    flmatMul2(&m, &D_002771E0);
    flvecApplyMatTrans(out, v, &m);
}

/* Copies scratchpad matrix n (at 0x70003700) to dst. */
void copy_scratchpad_matrix_slot(Mat44 *dst, s32 n) {
    *dst = ((Mat44 *)PS2_SPR(0x70003700))[n];
}

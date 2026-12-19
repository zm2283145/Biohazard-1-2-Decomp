/* BOTH GAMES | engine > drawing > projection.c */
/* The projection: a perspective matrix into one of the scratchpad's matrix slots, then the
   matrices the renderer derives from it. */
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
extern Mat44 gProjViewportMatrix;
extern Mat44 flACRVIEWPORT;
extern f32 flViewportCY;
extern f32 flViewportCX;
extern f32 flViewportDY;
extern f32 flViewportDX;
extern s32 flHeight;          /* frame buffer height */
extern s32 flWidth;          /* frame buffer width */
s32 flPS2SendRenderState_SCISSOR(s32 dx, s32 dy, s32 dw, s32 dh, u32 context);

/* flmatMakeProjection: matrix maths, make projection.
   A perspective matrix (fov in radians, aspect = width / height).
   Both games. */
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

/* flPS2MakeClipProjection: Capcom's PS2 hardware code, make clip projection.
   The projection scaled to the screen.
   Both games. */
// src: MH1 0x00171730
void flPS2MakeClipProjection(void *m) {
    flmatCopy(&flPS2CLIPPROJ, m);
    flPS2CLIPPROJ.m[0][0] = 2.0f * flPS2CLIPPROJ.m[0][0] / (flViewportLX / (0.5f * flViewportDW));
    flPS2CLIPPROJ.m[1][1] = 2.0f * flPS2CLIPPROJ.m[1][1] / (flViewportLY / (0.5f * flViewportDH));
}

/* Builds the projection matrix for a slot, with its clip version, from the near and far planes, field of view and
   aspect ratio.
   Both games. */
void flmatrMakeProjection(s32 slot, f32 a, f32 b, f32 fov, f32 aspect) {
    Mat44 *m = &((Mat44 *)PS2_SPR(0x70003700))[slot];

    flmatMakeProjection(m, a, b, fov, aspect);
    flPS2MakeClipProjection(m);
    flmatMul(&flPS2VIEWPROJ, PS2_SPR(0x70003F00), PS2_SPR(0x70003F80));
    flmatMul(&gProjViewportMatrix, PS2_SPR(0x70003F00), &flACRVIEWPORT);
}

/* flmatMakeViewport: matrix maths, make viewport.
   Builds the viewport matrix m that puts a picture in the screen area x, y, w, h with depths zn to zf, sets the
   viewport
   globals, the clip viewport and the matrix flACRVIEWPORT to it. Both games build this one (the Street Fighter donor's
   copy that File 2 once held was never linked, so it is gone).
   Both games. */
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
    flmatInit(&flACRVIEWPORT);
    flACRVIEWPORT.m[0][0] = fw;
    flACRVIEWPORT.m[1][1] = -fh;
    flACRVIEWPORT.m[3][2] = zn;
    dz = zf - zn;
    flACRVIEWPORT.m[3][3] = 1.0f;
    flACRVIEWPORT.m[2][2] = dz;
    flACRVIEWPORT.m[3][0] = (f32)x + fw;
    flACRVIEWPORT.m[3][1] = (f32)y + fh;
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
    flViewportDX = fx;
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

/* A viewport in matrix slot `slot` (and the GS scissor for it).
   Both games. */
void flmatrMakeViewport(s32 slot, s32 x, s32 y, s32 w, s32 h, f32 zn, f32 zf) {
    flmatMakeViewport(&((Mat44 *)PS2_SPR(0x70003700))[slot], x, y, w, h, zn, zf);
    flPS2MakeClipProjection(PS2_SPR(0x70003F00));
    flmatMul(&flPS2VIEWPROJ, PS2_SPR(0x70003F00), PS2_SPR(0x70003F80));
    flmatMul(&gProjViewportMatrix, PS2_SPR(0x70003F00), &flACRVIEWPORT);
    if (flPs2State.field == 0) {
        y /= 2;
        h /= 2;
    }
    flPS2SendRenderState_SCISSOR(x, y, w, h, 2);
}

/* Inverts a rotation + translation matrix in place.
   Both games. */
void Mat_InvertRigid(Mat44 *m) {
    Vec3 t;

    t.x = -m->m[3][0];
    t.y = -m->m[3][1];
    t.z = -m->m[3][2];
    flmatTranspose33(m);
    flvecApplyMat33(m->m[3], &t, m);
}

/* Moves a matrix by (x, y, z).
   Both games. */
void add_matrix_translation_xyz(Mat44 *m, f32 x, f32 y, f32 z) {
    m->m[3][0] += x;
    m->m[3][1] += y;
    m->m[3][2] += z;
}

/* Moves a matrix by v.
   Both games. */
// src: MH1 0x00171EA0
void flmatAddTrans2(void *lpmat, const void *trans) {
    Mat44 *m = lpmat;
    const f32 *v = trans;

    m->m[3][0] += v[0];
    m->m[3][1] += v[1];
    m->m[3][2] += v[2];
}

/* Sets the translation row.
   Both games. */
// src: MH1 0x00171E90
void flmatSetTrans(void *lpmat, f32 x, f32 y, f32 z) {
    f32 *m = lpmat;

    m[12] = x;
    m[13] = y;
    m[14] = z;
}

/* A matrix's translation row.
   Both games. */
// src: MH1 0x00171EE0
void flmatGetTrans(void *trans, const void *lpmat) {
    f32 *out = trans;
    const Mat44 *m = lpmat;

    out[0] = m->m[3][0];
    out[1] = m->m[3][1];
    out[2] = m->m[3][2];
}

/* flmatCopy33: matrix maths, copy 33.
   Copies a matrix's 3x3 part.
   Both games. */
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

/* clang-format off */
/* Every component of the 4x4 matrix m times s (VU0).
   Both games. */
/* match: the VU0 macro instructions have no C form in this compiler, so the body is inline assembly. */
asm void Mat_ScaleAll(void *m, f32 s) {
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
/* flmatScale33: matrix maths, scale 33.
   The 3x3 part of m times s (VU0).
   Both games. */
/* match: the VU0 macro instructions have no C form in this compiler, so the body is inline assembly. */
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

/* flmatScaleFactor33: matrix maths, scale factor 33.
   Scales m by (x, y, z).
   Both games. */
// src: MH1 0x00171E50
void flmatScaleFactor33(void *m, f32 x, f32 y, f32 z) {
    Mat44 s;

    flmatMakeScale33(&s, x, y, z);
    flmatMul33_2(m, &s);
}

/* v on screen: through the world-to-view (scratchpad 0x3700), view-to-screen (0x3F40) and
   gProjViewportMatrix matrices.
   Both games. */
void flvecrRotTransPers(void *out, const void *v) {
    Mat44 m;

    flmatMul(&m, PS2_SPR(0x70003700), PS2_SPR(0x70003F40));
    flmatMul2(&m, &gProjViewportMatrix);
    flvecApplyMatTrans(out, v, &m);
}

/* Copies scratchpad matrix n (at 0x70003700) to dst.
   Both games. */
void Mat_CopySlot(Mat44 *dst, s32 n) {
    *dst = ((Mat44 *)PS2_SPR(0x70003700))[n];
}

/* The three axis words of a vector, for copying. */
typedef struct {
    f32 x, y, z;
} BasisAxis;




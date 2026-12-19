/* BOTH GAMES | engine > drawing > mat_build_basis_xy.c */
/* The projection: a perspective matrix into one of the scratchpad's matrix slots, then the
   matrices the renderer derives from it. */
#include "common.h"
#include "ps2mem.h"
#include "system.h"
#include "vu0.h"

/* A perspective matrix (fov in radians, aspect = width / height). */
// src: MH1 0x00171660

/* The projection scaled to the screen. */
// src: MH1 0x00171730

/* Moves a matrix by v. */
// src: MH1 0x00171EA0

/* Sets the translation row. */
// src: MH1 0x00171E90

/* A matrix's translation row. */
// src: MH1 0x00171EE0

/* Copies a matrix's 3x3 part. */
// src: MH1-SYM 0x00172CE0

/* The three axis words of a vector, for copying into aligned stack quadwords. */
typedef struct {
    f32 x, y, z;
} BasisAxis;

/* Scales m by (x, y, z). */
// src: MH1 0x00171E50

/* Builds an orthonormal 4x4 basis matrix: row 0 is a normalised, row 2 is a x b normalised, and row 1 completes the
   basis.
   match: VU0 vector instructions and four distinct float-register stores for the homogeneous column (in C the compiler
   merges the three 0.0f stores into one register or integer zero stores).
   Both games. */
void Mat_MakeBasisXAxisXY(void *lpmat, const void *a, const void *b) {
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
   match: VU0 vector instructions and four distinct float-register stores for the homogeneous column.
   Both games. */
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
   match: VU0 vector instructions and four distinct float-register stores for the homogeneous column.
   Both games. */
void Mat_MakeBasisYAxisYZ(void *lpmat, const void *a, const void *b) {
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
   match: VU0 vector instructions and four distinct float-register stores for the homogeneous column.
   Both games. */
void Mat_MakeBasisZAxisZY(void *lpmat, const void *dir, const void *up) {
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

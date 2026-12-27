// cc: ee-gcc2.9-991111-01+as210 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libvu0 > run6_lib_libvu0.c */
/* Sony's libvu0: vector and matrix maths on the VU0 coprocessor, written from the disassembly. The VU0 instructions
   are in asm blocks (the compiler cannot emit them); each function masks interrupts around its block. */

#include "sdk/eesdk.h"

/* a GIF packet of two quadwords: VIF1 FLUSHA and DIRECT, then an empty GIF tag */
unsigned int D_00211F30[8] __attribute__((aligned(16))) = {
    0x01000404, 0x20000000, 0x00000000, 0x05000000, 0x04000000, 0x00000000, 0x00000000, 0x00000000,
};

/* v0 = m0 * v1. */
void sceVu0ApplyMatrix(f32 *v0, f32 (*m0)[4], f32 *v1) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "lqc2 vf5,0x10(%1)\n\t"
        "lqc2 vf6,0x20(%1)\n\t"
        "lqc2 vf7,0x30(%1)\n\t"
        "lqc2 vf8,0x0(%2)\n\t"
        "vmulax.xyzw ACC,vf4,vf8x\n\t"
        "vmadday.xyzw ACC,vf5,vf8y\n\t"
        "vmaddaz.xyzw ACC,vf6,vf8z\n\t"
        "vmaddw.xyzw vf9,vf7,vf8w\n\t"
        "sqc2 vf9,0x0(%0)\n\t"
        : : "r"(v0), "r"(m0), "r"(v1));
    if (ie) {
        EIntr();
    }
}

/* m0 = m1 * m2. */
void sceVu0MulMatrix(f32 (*m0)[4], f32 (*m1)[4], f32 (*m2)[4]) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "lqc2 vf5,0x10(%1)\n\t"
        "lqc2 vf6,0x20(%1)\n\t"
        "lqc2 vf7,0x30(%1)\n\t"
        "li $7,4\n\t"
        "1:\n\t"
        "lqc2 vf8,0x0(%2)\n\t"
        "vmulax.xyzw ACC,vf4,vf8x\n\t"
        "vmadday.xyzw ACC,vf5,vf8y\n\t"
        "vmaddaz.xyzw ACC,vf6,vf8z\n\t"
        "vmaddw.xyzw vf9,vf7,vf8w\n\t"
        "sqc2 vf9,0x0(%0)\n\t"
        "addi $7,$7,-1\n\t"
        "addi %2,%2,0x10\n\t"
        ".set noreorder\n\t"
        "bne $0,$7,1b\n\t"
        "addi %0,%0,0x10\n\t"
        ".set reorder\n\t"
        : : "r"(m0), "r"(m1), "r"(m2) : "$7");
    if (ie) {
        EIntr();
    }
}

/* v0 = v1 x v2 (w cleared). */
void sceVu0OuterProduct(f32 *v0, f32 *v1, f32 *v2) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "lqc2 vf5,0x0(%2)\n\t"
        "vopmula.xyz ACC,vf4,vf5\n\t"
        "vopmsub.xyz vf6,vf5,vf4\n\t"
        "vsub.w vf6,vf6,vf6\n\t"
        "sqc2 vf6,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1), "r"(v2));
    if (ie) {
        EIntr();
    }
}

/* The dot product of the xyz of v0 and v1. */
f32 sceVu0InnerProduct(f32 *v0, f32 *v1) {
    f32 ret;
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "lqc2 vf5,0x0(%2)\n\t"
        "vmul.xyz vf5,vf4,vf5\n\t"
        "vaddy.x vf5,vf5,vf5y\n\t"
        "vaddz.x vf5,vf5,vf5z\n\t"
        "qmfc2 $2,vf5\n\t"
        "mtc1 $2,%0\n\t"
        : "=f"(ret) : "r"(v0), "r"(v1) : "$2");
    if (ie) {
        EIntr();
    }

    return ret;
}

/* v0 = v1 scaled to unit length (w cleared). */
void sceVu0Normalize(f32 *v0, f32 *v1) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "vmul.xyz vf5,vf4,vf4\n\t"
        "vaddy.x vf5,vf5,vf5y\n\t"
        "vaddz.x vf5,vf5,vf5z\n\t"
        /* match: vsqrt Q,vf5x, as a word: ee-as sets a field the original leaves clear */
        ".word 0x4A0503BD\n\t"
        "vwaitq\n\t"
        "vaddq.x vf5,vf0,Q\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vdiv Q,vf0w,vf5x\n\t"
        "vsub.xyzw vf6,vf0,vf0\n\t"
        "vwaitq\n\t"
        "vmulq.xyz vf6,vf4,Q\n\t"
        "sqc2 vf6,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1));
    if (ie) {
        EIntr();
    }
}

/* m0 = transpose of m1. */
void sceVu0TransposeMatrix(f32 (*m0)[4], f32 (*m1)[4]) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lq $8,0x0(%1)\n\t"
        "lq $9,0x10(%1)\n\t"
        "lq $10,0x20(%1)\n\t"
        "lq $11,0x30(%1)\n\t"
        "pextlw $12,$9,$8\n\t"
        "pextuw $13,$9,$8\n\t"
        "pextlw $14,$11,$10\n\t"
        "pextuw $15,$11,$10\n\t"
        "pcpyld $8,$14,$12\n\t"
        "pcpyud $9,$12,$14\n\t"
        "pcpyld $10,$15,$13\n\t"
        "pcpyud $11,$13,$15\n\t"
        "sq $8,0x0(%0)\n\t"
        "sq $9,0x10(%0)\n\t"
        "sq $10,0x20(%0)\n\t"
        "sq $11,0x30(%0)\n\t"
        : : "r"(m0), "r"(m1) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15");
    if (ie) {
        EIntr();
    }
}

/* m0 = inverse of m1, a rotation and translation matrix: the rotation transposed, the translation turned back. */
void sceVu0InversMatrix(f32 (*m0)[4], f32 (*m1)[4]) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lq $8,0x0(%1)\n\t"
        "lq $9,0x10(%1)\n\t"
        "lq $10,0x20(%1)\n\t"
        "lqc2 vf4,0x30(%1)\n\t"
        "vmove.xyzw vf5,vf4\n\t"
        "vsub.xyz vf4,vf4,vf4\n\t"
        "vmove.xyzw vf9,vf4\n\t"
        "qmfc2 $11,vf4\n\t"
        "pextlw $12,$9,$8\n\t"
        "pextuw $13,$9,$8\n\t"
        "pextlw $14,$11,$10\n\t"
        "pextuw $15,$11,$10\n\t"
        "pcpyld $8,$14,$12\n\t"
        "pcpyud $9,$12,$14\n\t"
        "pcpyld $10,$15,$13\n\t"
        "qmtc2 $8,vf6\n\t"
        "qmtc2 $9,vf7\n\t"
        "qmtc2 $10,vf8\n\t"
        "vmulax.xyz ACC,vf6,vf5x\n\t"
        "vmadday.xyz ACC,vf7,vf5y\n\t"
        "vmaddz.xyz vf4,vf8,vf5z\n\t"
        "vsub.xyz vf4,vf9,vf4\n\t"
        "sq $8,0x0(%0)\n\t"
        "sq $9,0x10(%0)\n\t"
        "sq $10,0x20(%0)\n\t"
        "sqc2 vf4,0x30(%0)\n\t"
        : : "r"(m0), "r"(m1) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15");
    if (ie) {
        EIntr();
    }
}

/* v0 = v1 / q. */
void sceVu0DivVector(f32 *v0, f32 *v1, f32 q) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "mfc1 $8,%2\n\t"
        "qmtc2 $8,vf5\n\t"
        "vdiv Q,vf0w,vf5x\n\t"
        "vwaitq\n\t"
        "vmulq.xyzw vf4,vf4,Q\n\t"
        "sqc2 vf4,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1), "f"(q) : "$8");
    if (ie) {
        EIntr();
    }
}

/* The xyz of v0 = v1 / q. */
void sceVu0DivVectorXYZ(f32 *v0, f32 *v1, f32 q) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "mfc1 $8,%2\n\t"
        "qmtc2 $8,vf5\n\t"
        "vdiv Q,vf0w,vf5x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz vf4,vf4,Q\n\t"
        "sqc2 vf4,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1), "f"(q) : "$8");
    if (ie) {
        EIntr();
    }
}

/* v0 = v1 * t + v2 * (1 - t). */
void sceVu0InterVector(f32 *v0, f32 *v1, f32 *v2, f32 t) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "lqc2 vf5,0x0(%2)\n\t"
        "mfc1 $8,%3\n\t"
        "qmtc2 $8,vf6\n\t"
        "vaddw.x vf7,vf0,vf0w\n\t"
        "vsub.x vf8,vf7,vf6\n\t"
        "vmulax.xyzw ACC,vf4,vf6x\n\t"
        "vmaddx.xyzw vf9,vf5,vf8x\n\t"
        "sqc2 vf9,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1), "r"(v2), "f"(t) : "$8");
    if (ie) {
        EIntr();
    }
}

/* v0 = v1 + v2. */
void sceVu0AddVector(f32 *v0, f32 *v1, f32 *v2) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "lqc2 vf5,0x0(%2)\n\t"
        "vadd.xyzw vf6,vf4,vf5\n\t"
        "sqc2 vf6,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1), "r"(v2));
    if (ie) {
        EIntr();
    }
}

/* v0 = v1 - v2. */
void sceVu0SubVector(f32 *v0, f32 *v1, f32 *v2) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "lqc2 vf5,0x0(%2)\n\t"
        "vsub.xyzw vf6,vf4,vf5\n\t"
        "sqc2 vf6,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1), "r"(v2));
    if (ie) {
        EIntr();
    }
}

/* v0 = v1 * v2. */
void sceVu0MulVector(f32 *v0, f32 *v1, f32 *v2) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "lqc2 vf5,0x0(%2)\n\t"
        "vmul.xyzw vf6,vf4,vf5\n\t"
        "sqc2 vf6,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1), "r"(v2));
    if (ie) {
        EIntr();
    }
}

/* v0 = v1 * s. */
void sceVu0ScaleVector(f32 *v0, f32 *v1, f32 s) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "mfc1 $8,%2\n\t"
        "qmtc2 $8,vf5\n\t"
        "vmulx.xyzw vf6,vf4,vf5x\n\t"
        "sqc2 vf6,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1), "f"(s) : "$8");
    if (ie) {
        EIntr();
    }
}

/* m0 = m1 moved by tv. */
void sceVu0TransMatrix(f32 (*m0)[4], f32 (*m1)[4], f32 *tv) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%2)\n\t"
        "lqc2 vf5,0x30(%1)\n\t"
        "lq $7,0x0(%1)\n\t"
        "lq $8,0x10(%1)\n\t"
        "lq $9,0x20(%1)\n\t"
        "vadd.xyz vf5,vf5,vf4\n\t"
        "sq $7,0x0(%0)\n\t"
        "sq $8,0x10(%0)\n\t"
        "sq $9,0x20(%0)\n\t"
        "sqc2 vf5,0x30(%0)\n\t"
        : : "r"(m0), "r"(m1), "r"(tv) : "$7", "$8", "$9");
    if (ie) {
        EIntr();
    }
}

/* v0 = v1. */
void sceVu0CopyVector(f32 *v0, f32 *v1) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lq $6,0x0(%1)\n\t"
        "sq $6,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1) : "$6");
    if (ie) {
        EIntr();
    }
}

/* m0 = m1. */
void sceVu0CopyMatrix(f32 (*m0)[4], f32 (*m1)[4]) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lq $6,0x0(%1)\n\t"
        "lq $7,0x10(%1)\n\t"
        "lq $8,0x20(%1)\n\t"
        "lq $9,0x30(%1)\n\t"
        "sq $6,0x0(%0)\n\t"
        "sq $7,0x10(%0)\n\t"
        "sq $8,0x20(%0)\n\t"
        "sq $9,0x30(%0)\n\t"
        : : "r"(m0), "r"(m1) : "$6", "$7", "$8", "$9");
    if (ie) {
        EIntr();
    }
}

/* Converts v1 from floats to fixed point with 4 fraction bits into v0. */
void sceVu0FTOI4Vector(s32 *v0, f32 *v1) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "vftoi4.xyzw vf5,vf4\n\t"
        "sqc2 vf5,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1));
    if (ie) {
        EIntr();
    }
}

/* Converts v1 from floats to integers into v0. */
void sceVu0FTOI0Vector(s32 *v0, f32 *v1) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "vftoi0.xyzw vf5,vf4\n\t"
        "sqc2 vf5,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1));
    if (ie) {
        EIntr();
    }
}

/* Converts v1 from fixed point with 4 fraction bits to floats into v0. */
void sceVu0ITOF4Vector(f32 *v0, s32 *v1) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "vitof4.xyzw vf5,vf4\n\t"
        "sqc2 vf5,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1));
    if (ie) {
        EIntr();
    }
}

/* Converts v1 from integers to floats into v0. */
void sceVu0ITOF0Vector(f32 *v0, s32 *v1) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "vitof0.xyzw vf5,vf4\n\t"
        "sqc2 vf5,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1));
    if (ie) {
        EIntr();
    }
}

/* m0 = the identity matrix. */
void sceVu0UnitMatrix(f32 (*m0)[4]) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "vsub.xyzw vf4,vf0,vf0\n\t"
        "vadd.w vf4,vf4,vf0\n\t"
        "vmr32.xyzw vf5,vf4\n\t"
        "vmr32.xyzw vf6,vf5\n\t"
        "vmr32.xyzw vf7,vf6\n\t"
        "sqc2 vf4,0x30(%0)\n\t"
        "sqc2 vf5,0x20(%0)\n\t"
        "sqc2 vf6,0x10(%0)\n\t"
        "sqc2 vf7,0x0(%0)\n\t"
        : : "r"(m0));
    if (ie) {
        EIntr();
    }
}

/* m0 = m1 rotated by r radians about the Z axis. */
void sceVu0RotMatrixZ(f32 (*m0)[4], f32 (*m1)[4], f32 r) {
    s32 ie = DIntr();

    /* the angle becomes pi/2 - |r| in vf6 and its sign goes in $7, as _sceVu0ecossin reads them */
    __asm__ __volatile__(
        "mtc1 $0,$f0\n\t"
        "c.olt.s %0,$f0\n\t"
        "li.s $f0,1.5707964\n\t"
        "bc1f 1f\n\t"
        "add.s %0,$f0,%0\n\t"
        "li $7,1\n\t"
        "j 2f\n\t"
        "1:\n\t"
        "sub.s %0,$f0,%0\n\t"
        "move $7,$0\n\t"
        "2:\n\t"
        "mfc1 $8,%0\n\t"
        "qmtc2 $8,vf6\n\t"
        "move $6,$31\n\t"
        ".set noreorder\n\t"
        "jal _sceVu0ecossin\n\t"
        "nop\n\t"
        ".set reorder\n\t"
        "move $31,$6\n\t"
        : "+f"(r) : : "$6", "$7", "$8", "$f0");
    __asm__ __volatile__(
        "vmove.xyzw vf6,vf5\n\t"
        "vmove.xyzw vf7,vf5\n\t"
        "vmove.xyzw vf9,vf0\n\t"
        "vsub.xyz vf9,vf9,vf9\n\t"
        "vmr32.xyzw vf8,vf9\n\t"
        "vsub.zw vf4,vf4,vf4\n\t"
        "vaddx.y vf6,vf5,vf4x\n\t"
        "vaddy.x vf6,vf5,vf4y\n\t"
        "vsubx.x vf7,vf5,vf4x\n\t"
        "vaddy.y vf7,vf5,vf4y\n\t"
        "li $7,4\n\t"
        "1:\n\t"
        "lqc2 vf4,0x0(%1)\n\t"
        "vmulax.xyzw ACC,vf6,vf4x\n\t"
        "vmadday.xyzw ACC,vf7,vf4y\n\t"
        "vmaddaz.xyzw ACC,vf8,vf4z\n\t"
        "vmaddw.xyzw vf5,vf9,vf4w\n\t"
        "sqc2 vf5,0x0(%0)\n\t"
        "addi $7,$7,-1\n\t"
        "addi %1,%1,0x10\n\t"
        ".set noreorder\n\t"
        "bne $0,$7,1b\n\t"
        "addi %0,%0,0x10\n\t"
        ".set reorder\n\t"
        : : "r"(m0), "r"(m1) : "$7");
    if (ie) {
        EIntr();
    }
}

/* m0 = m1 rotated by r radians about the X axis. */
void sceVu0RotMatrixX(f32 (*m0)[4], f32 (*m1)[4], f32 r) {
    s32 ie = DIntr();

    /* the angle becomes pi/2 - |r| in vf6 and its sign goes in $7, as _sceVu0ecossin reads them */
    __asm__ __volatile__(
        "mtc1 $0,$f0\n\t"
        "c.olt.s %0,$f0\n\t"
        "li.s $f0,1.5707964\n\t"
        "bc1f 1f\n\t"
        "add.s %0,$f0,%0\n\t"
        "li $7,1\n\t"
        "j 2f\n\t"
        "1:\n\t"
        "sub.s %0,$f0,%0\n\t"
        "move $7,$0\n\t"
        "2:\n\t"
        "mfc1 $8,%0\n\t"
        "qmtc2 $8,vf6\n\t"
        "move $6,$31\n\t"
        ".set noreorder\n\t"
        "jal _sceVu0ecossin\n\t"
        "nop\n\t"
        ".set reorder\n\t"
        "move $31,$6\n\t"
        : "+f"(r) : : "$6", "$7", "$8", "$f0");
    __asm__ __volatile__(
        "vmove.xyzw vf6,vf5\n\t"
        "vmove.xyzw vf7,vf5\n\t"
        "vmove.xyzw vf8,vf5\n\t"
        "vmove.xyzw vf9,vf5\n\t"
        "vaddw.x vf6,vf5,vf0w\n\t"
        "vaddw.w vf9,vf5,vf0w\n\t"
        "vsub.zw vf4,vf4,vf4\n\t"
        "vaddx.z vf7,vf5,vf4x\n\t"
        "vaddy.y vf7,vf5,vf4y\n\t"
        "vsubx.y vf8,vf5,vf4x\n\t"
        "vaddy.z vf8,vf5,vf4y\n\t"
        "li $7,4\n\t"
        "1:\n\t"
        "lqc2 vf4,0x0(%1)\n\t"
        "vmulax.xyzw ACC,vf6,vf4x\n\t"
        "vmadday.xyzw ACC,vf7,vf4y\n\t"
        "vmaddaz.xyzw ACC,vf8,vf4z\n\t"
        "vmaddw.xyzw vf5,vf9,vf4w\n\t"
        "sqc2 vf5,0x0(%0)\n\t"
        "addi $7,$7,-1\n\t"
        "addi %1,%1,0x10\n\t"
        ".set noreorder\n\t"
        "bne $0,$7,1b\n\t"
        "addi %0,%0,0x10\n\t"
        ".set reorder\n\t"
        : : "r"(m0), "r"(m1) : "$7");
    if (ie) {
        EIntr();
    }
}

/* m0 = m1 rotated by r radians about the Y axis. */
void sceVu0RotMatrixY(f32 (*m0)[4], f32 (*m1)[4], f32 r) {
    s32 ie = DIntr();

    /* the angle becomes pi/2 - |r| in vf6 and its sign goes in $7, as _sceVu0ecossin reads them */
    __asm__ __volatile__(
        "mtc1 $0,$f0\n\t"
        "c.olt.s %0,$f0\n\t"
        "li.s $f0,1.5707964\n\t"
        "bc1f 1f\n\t"
        "add.s %0,$f0,%0\n\t"
        "li $7,1\n\t"
        "j 2f\n\t"
        "1:\n\t"
        "sub.s %0,$f0,%0\n\t"
        "move $7,$0\n\t"
        "2:\n\t"
        "mfc1 $8,%0\n\t"
        "qmtc2 $8,vf6\n\t"
        "move $6,$31\n\t"
        ".set noreorder\n\t"
        "jal _sceVu0ecossin\n\t"
        "nop\n\t"
        ".set reorder\n\t"
        "move $31,$6\n\t"
        : "+f"(r) : : "$6", "$7", "$8", "$f0");
    __asm__ __volatile__(
        "vmove.xyzw vf6,vf5\n\t"
        "vmove.xyzw vf7,vf5\n\t"
        "vmove.xyzw vf8,vf5\n\t"
        "vmove.xyzw vf9,vf5\n\t"
        "vaddw.y vf7,vf5,vf0w\n\t"
        "vaddw.w vf9,vf5,vf0w\n\t"
        "vsub.zw vf4,vf4,vf4\n\t"
        "vsubx.z vf6,vf5,vf4x\n\t"
        "vaddy.x vf6,vf5,vf4y\n\t"
        "vaddx.x vf8,vf5,vf4x\n\t"
        "vaddy.z vf8,vf5,vf4y\n\t"
        "li $7,4\n\t"
        "1:\n\t"
        "lqc2 vf4,0x0(%1)\n\t"
        "vmulax.xyzw ACC,vf6,vf4x\n\t"
        "vmadday.xyzw ACC,vf7,vf4y\n\t"
        "vmaddaz.xyzw ACC,vf8,vf4z\n\t"
        "vmaddw.xyzw vf5,vf9,vf4w\n\t"
        "sqc2 vf5,0x0(%0)\n\t"
        "addi $7,$7,-1\n\t"
        "addi %1,%1,0x10\n\t"
        ".set noreorder\n\t"
        "bne $0,$7,1b\n\t"
        "addi %0,%0,0x10\n\t"
        ".set reorder\n\t"
        : : "r"(m0), "r"(m1) : "$7");
    if (ie) {
        EIntr();
    }
}

/* v0 = v1 with each element held between min and max. */
void sceVu0ClampVector(f32 *v0, f32 *v1, f32 min, f32 max) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "mfc1 $8,%2\n\t"
        "mfc1 $9,%3\n\t"
        "lqc2 vf6,0x0(%1)\n\t"
        "qmtc2 $8,vf4\n\t"
        "qmtc2 $9,vf5\n\t"
        "vmaxx.xyzw vf6,vf6,vf4x\n\t"
        "vminix.xyzw vf6,vf6,vf5x\n\t"
        "sqc2 vf6,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1), "f"(min), "f"(max) : "$8", "$9");
    if (ie) {
        EIntr();
    }
}

/* Projects n points of v1 through m0 into screen coordinates; mode picks an integer z and w. */
void sceVu0RotTransPersN(s32 (*v0)[4], f32 (*m0)[4], f32 (*v1)[4], s32 n, s32 mode) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "lqc2 vf5,0x10(%1)\n\t"
        "lqc2 vf6,0x20(%1)\n\t"
        "lqc2 vf7,0x30(%1)\n\t"
        "1:\n\t"
        "lqc2 vf8,0x0(%2)\n\t"
        "vmulax.xyzw ACC,vf4,vf8x\n\t"
        "vmadday.xyzw ACC,vf5,vf8y\n\t"
        "vmaddaz.xyzw ACC,vf6,vf8z\n\t"
        "vmaddw.xyzw vf9,vf7,vf8w\n\t"
        "vdiv Q,vf0w,vf9w\n\t"
        "vwaitq\n\t"
        "vmulq.xyz vf9,vf9,Q\n\t"
        "vftoi4.xyzw vf10,vf9\n\t"
        "beqz %4,2f\n\t"
        "vftoi0.zw vf10,vf9\n\t"
        "2:\n\t"
        "sqc2 vf10,0x0(%0)\n\t"
        "addi %3,%3,-1\n\t"
        "addi %2,%2,0x10\n\t"
        ".set noreorder\n\t"
        "bne $0,%3,1b\n\t"
        "addi %0,%0,0x10\n\t"
        ".set reorder\n\t"
        : : "r"(v0), "r"(m0), "r"(v1), "r"(n), "r"(mode));
    if (ie) {
        EIntr();
    }
}

/* Projects the point v1 through m0 into screen coordinates; mode picks an integer z and w. */
void sceVu0RotTransPers(s32 *v0, f32 (*m0)[4], f32 *v1, s32 mode) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "lqc2 vf5,0x10(%1)\n\t"
        "lqc2 vf6,0x20(%1)\n\t"
        "lqc2 vf7,0x30(%1)\n\t"
        "lqc2 vf8,0x0(%2)\n\t"
        "vmulax.xyzw ACC,vf4,vf8x\n\t"
        "vmadday.xyzw ACC,vf5,vf8y\n\t"
        "vmaddaz.xyzw ACC,vf6,vf8z\n\t"
        "vmaddw.xyzw vf9,vf7,vf8w\n\t"
        "vdiv Q,vf0w,vf9w\n\t"
        "vwaitq\n\t"
        "vmulq.xyz vf9,vf9,Q\n\t"
        "vftoi4.xyzw vf10,vf9\n\t"
        "beqz %3,2f\n\t"
        "vftoi0.zw vf10,vf9\n\t"
        "2:\n\t"
        "sqc2 vf10,0x0(%0)\n\t"
        : : "r"(v0), "r"(m0), "r"(v1), "r"(mode));
    if (ie) {
        EIntr();
    }
}

/* The xyz of v0 = v1 * t + v2 * (1 - t); w comes from v1. */
void sceVu0InterVectorXYZ(f32 *v0, f32 *v1, f32 *v2, f32 t) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "lqc2 vf5,0x0(%2)\n\t"
        "mfc1 $8,%3\n\t"
        "qmtc2 $8,vf6\n\t"
        "vmove.w vf9,vf4\n\t"
        "vaddw.x vf7,vf0,vf0w\n\t"
        "vsub.x vf8,vf7,vf6\n\t"
        "vmulax.xyz ACC,vf4,vf6x\n\t"
        "vmaddx.xyz vf9,vf5,vf8x\n\t"
        "sqc2 vf9,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1), "r"(v2), "f"(t) : "$8");
    if (ie) {
        EIntr();
    }
}

/* The xyz of v0 = v1 * s. */
void sceVu0ScaleVectorXYZ(f32 *v0, f32 *v1, f32 s) {
    s32 ie = DIntr();

    __asm__ __volatile__(
        "lqc2 vf4,0x0(%1)\n\t"
        "mfc1 $8,%2\n\t"
        "qmtc2 $8,vf5\n\t"
        "vmulx.xyz vf4,vf4,vf5x\n\t"
        "sqc2 vf4,0x0(%0)\n\t"
        : : "r"(v0), "r"(v1), "f"(s) : "$8");
    if (ie) {
        EIntr();
    }
}

/* Non-zero when the point v0 lies outside the 4096 x 4096 screen space. */
s32 sceVu0ClipScreen(f32 *v0) {
    register s32 clip __asm__("$3"); /* match: the clip flags are read into $3 and copied out after */
    s32 flags;
    s32 ie = DIntr();

    __asm__ __volatile__(
        "vsub.xyzw vf4,vf0,vf0\n\t"
        "li $3,0x4580000045800000\n\t"
        "lqc2 vf7,0x0(%1)\n\t"
        "qmtc2 $3,vf6\n\t"
        "ctc2 $0,$vi16\n\t"
        "vsub.xyw vf5,vf7,vf4\n\t"
        "vsub.xy vf5,vf6,vf7\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "cfc2 %0,$vi16\n\t"
        "andi %0,%0,0xc0\n\t"
        : "=r"(clip) : "r"(v0));
    flags = clip;
    if (ie) {
        EIntr();
    }
    return flags;
}

/* Non-zero when any of the three points lies outside the 4096 x 4096 screen space. */
s32 sceVu0ClipScreen3(f32 *v0, f32 *v1, f32 *v2) {
    register s32 clip __asm__("$3"); /* match: the clip flags are read into $3 and copied out after */
    s32 flags;
    s32 ie = DIntr();

    __asm__ __volatile__(
        "vsub.xyzw vf4,vf0,vf0\n\t"
        "li $3,0x4580000045800000\n\t"
        "lqc2 vf6,0x0(%1)\n\t"
        "lqc2 vf8,0x0(%2)\n\t"
        "lqc2 vf9,0x0(%3)\n\t"
        "qmtc2 $3,vf7\n\t"
        "ctc2 $0,$vi16\n\t"
        "vsub.xyw vf5,vf6,vf4\n\t"
        "vsub.xy vf5,vf7,vf6\n\t"
        "vsub.xyw vf5,vf8,vf4\n\t"
        "vsub.xy vf5,vf7,vf8\n\t"
        "vsub.xyw vf5,vf9,vf4\n\t"
        "vsub.xy vf5,vf7,vf9\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "cfc2 %0,$vi16\n\t"
        "andi %0,%0,0xc0\n\t"
        : "=r"(clip) : "r"(v0), "r"(v1), "r"(v2));
    flags = clip;
    if (ie) {
        EIntr();
    }
    return flags;
}

/* Stops VU1's microprogram and clears VIF1, then feeds VIF1 the two quadwords that reset it. */
void sceVpu0Reset(void) {
    s32 ie = DIntr();

    *(volatile u32 *)0x10003830 = 0;
    *(volatile u32 *)0x10003820 = 0;
    *(volatile u32 *)0x10003810 = 1;
    __asm__ __volatile__("cfc2 $8,$vi28\n\tori $8,$8,0x2\n\tctc2 $8,$vi28\n\tsync.p" : : : "$8");
    *(volatile u128 *)0x10004000 = ((u128 *)D_00211F30)[0];
    *(volatile u128 *)0x10004000 = ((u128 *)D_00211F30)[1];
    if (ie) {
        EIntr();
    }
}

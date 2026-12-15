// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > libc_127158.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/libc/libc_127158.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define Newlib_B2d _b2d
#define SoftFloat_DoubleDivide dpdiv

__asm__(".set nomove");

/* the original was assembled without delay-slot filling */
typedef unsigned int __ULong;

typedef unsigned int __uint32_t;

typedef struct _Bigint {
    struct _Bigint *_next;
    int _k, _maxwds, _sign, _wds;
    __ULong _x[1];
} _Bigint;

extern union double_union {
    double d;
    __uint32_t i[2];
};

#define word0(x) (x.i[1])
#define Exp_msk1 0x100000

extern double Newlib_B2d(_Bigint *a, int *e);

extern double SoftFloat_DoubleDivide(double a, double b);

// src: SYPHON src/lib/libc/libc_127158.c Newlib_Ratio
double Newlib_Ratio(_Bigint *a, _Bigint *b) __asm__("_ratio");

double Newlib_Ratio(_Bigint *a, _Bigint *b)  {
    union double_union da, db;
    int k, ka, kb;

    da.d = Newlib_B2d(a, &ka);
    db.d = Newlib_B2d(b, &kb);
    k = ka - kb + 32 * (a->_wds - b->_wds);
    if (k > 0)
        word0(da) += k * Exp_msk1;
    else {
        k = -k;
        word0(db) += k * Exp_msk1;
    }
    return SoftFloat_DoubleDivide(da.d, db.d);
}

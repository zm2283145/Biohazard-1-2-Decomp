// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > libgcc > libgcc.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgcc/libgcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

typedef double DFtype;

typedef union { float value; unsigned int value_raw; struct { unsigned int fraction:23; unsigned int exp:8; unsigned int sign:1; } bits; } FLO_0011BCE0;

typedef struct { int class; unsigned int sign; int normal_exp; union { unsigned int ll; } fraction; } fpn_0011BCE0;

// src: SYPHON src/lib/libgcc/libgcc.c SoftFloat_UnpackFloat
void SoftFloat_UnpackFloat(FLO_0011BCE0 *src, fpn_0011BCE0 *dst) __asm__("__unpack_f");

void SoftFloat_UnpackFloat(FLO_0011BCE0 *src, fpn_0011BCE0 *dst)  {
  unsigned int fraction = src->bits.fraction;
  int exp = src->bits.exp;
  int sign = src->bits.sign;

  dst->sign = sign;
  if (exp == 0)
    {
      dst->class = 2;
    }
  else
    {
      dst->normal_exp = exp - 127;
      dst->class = 3;
      dst->fraction.ll = (fraction << 7) | (1 << 30);
    }
}

#include "libgcc/types_7.h"
#if 0 /* merge_units */
#endif /* merge_units */
#undef SoftFloat_PackFloat /* merge_units */

typedef union { float value; unsigned int value_raw; } FLO_0011BD70;

typedef struct { int class; unsigned int sign; int normal_exp; union { unsigned int ll; } fraction; } fpn_0011BD70;

#if 0 /* merge_units */

extern void SoftFloat_UnpackFloat(FLO_0011BD70 *src, fpn_0011BD70 *dst);

#endif /* merge_units */
#define SoftFloat_UnpackFloat(a0, a1) (SoftFloat_UnpackFloat((FLO_0011BCE0 *)(a0), (fpn_0011BCE0 *)(a1))) /* merge_units */
#undef SoftFloat_UnpackFloat /* merge_units */

typedef unsigned long fractype;

typedef unsigned int halffractype;

typedef enum { CLASS_SNAN, CLASS_QNAN, CLASS_ZERO, CLASS_NUMBER, CLASS_INFINITY } fp_class_type;

typedef struct {
    fp_class_type class;
    unsigned int sign;
    int normal_exp;
    union { fractype ll; halffractype l[2]; } fraction;
} fp_number_type;

typedef union {
    DFtype value;
    fractype value_raw;
    struct {
        fractype fraction:52 ;
        unsigned int exp:11 ;
        unsigned int sign:1 ;
    } bits;
} FLO_union_type;

/* merge_units: end func_0011BDB0 */

/* merge_units: begin sceSifStopModule */
// src: SYPHON src/lib/libgcc/libgcc.c SoftFloat_UnpackDouble
void SoftFloat_UnpackDouble(FLO_union_type *src, fp_number_type *dst) __asm__("__unpack_d");

void SoftFloat_UnpackDouble(FLO_union_type *src, fp_number_type *dst)  {
    fractype fraction = src->bits.fraction;
    int exp = src->bits.exp;
    int sign = src->bits.sign;
    dst->sign = sign;
    if (exp == 0) {
        dst->class = CLASS_ZERO;
    } else if (exp == 0x7FF) {
        dst->normal_exp = 0x3FF;
        if (fraction == 0) {
            dst->class = CLASS_INFINITY;
            dst->fraction.ll = (fractype)1 << 60;
        } else {
            if (fraction & ((fractype)1 << 51))
                dst->class = CLASS_QNAN;
            else
                dst->class = CLASS_SNAN;
            dst->fraction.ll = fraction;
        }
    } else {
        dst->normal_exp = exp - 0x3FF;
        dst->class = CLASS_NUMBER;
        dst->fraction.ll = (fraction << 8) | ((fractype)1 << 60);
    }
}

typedef union { DFtype value; fractype value_raw; } FLO_union_type_0011C1A8;

#if 0 /* merge_units */

extern void SoftFloat_UnpackDouble(FLO_union_type_0011C1A8* src, fp_number_type* dst);

#endif /* merge_units */
#define SoftFloat_UnpackDouble(a0, a1) (SoftFloat_UnpackDouble((FLO_union_type *)(a0), (a1))) /* merge_units */
#undef SoftFloat_UnpackDouble /* merge_units */

typedef union { DFtype value; fractype value_raw; } FLO_union_type_0011C200;

#if 0 /* merge_units */

extern void SoftFloat_UnpackDouble(FLO_union_type_0011C200* src, fp_number_type* dst);

#endif /* merge_units */
#define SoftFloat_UnpackDouble(a0, a1) (SoftFloat_UnpackDouble((FLO_union_type *)(a0), (a1))) /* merge_units */
#undef SoftFloat_UnpackDouble /* merge_units */

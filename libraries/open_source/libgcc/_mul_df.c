// cc: ee-gcc2.96 -O2 -G0 -DASM_ROOT -DVERSION_ -DSKIP_ASM
/* BOTH GAMES | libraries > open source > libgcc > _mul_df.c */
/* From Raidou's decomp (Megami-Decomps/raidou-decomp, used with the author's permission): src/shared/sdk/libgcc/_mul_df.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define __pack_df __pack_d
#define libgccDfInvalidResult __thenan_df
#define sdfUnpackDouble __unpack_d
#include "libgcc/common_10.h"
#include "libgcc/ps2asm_2.h"
#include "libgcc/sdk_libc.h"
#include "libgcc/sdk_libkernl_2.h"

typedef struct fp_number_type_df {
    s32 class;
    s32 sign;
    s32 normal_exp;
    u64 fraction;
} fp_number_type_df;

extern f64 __pack_df(const fp_number_type_df *u);

extern void sdfUnpackDouble(const double *x, fp_number_type_df *u);

extern const fp_number_type_df libgccDfInvalidResult;

static inline s32 dfIsNaN(const fp_number_type_df *number)  {
    return (u32)number->class < 2;
}

static inline s32 dfIsZero(const fp_number_type_df *number)  {
    return number->class == 2;
}

static inline s32 dfIsInfinity(const fp_number_type_df *number)  {
    return number->class == 4;
}

static inline const fp_number_type_df *dfMultiplyParts(fp_number_type_df *left,
                                                       fp_number_type_df *right,
                                                       fp_number_type_df *result)  {
    u64 leftLow;
    u64 leftHigh;
    u64 rightLow;
    u64 rightHigh;
    u64 lowProduct;
    u64 crossLeft;
    u64 crossRight;
    u64 cross;
    u64 low;
    u64 high;
    u64 highProduct;

    if (dfIsNaN(left)) {
        left->sign = left->sign != right->sign;
        return left;
    }
    if (dfIsNaN(right)) {
        right->sign = left->sign != right->sign;
        return right;
    }
    if (dfIsInfinity(left)) {
        if (dfIsZero(right)) {
            return &libgccDfInvalidResult;
        }
        left->sign = left->sign != right->sign;
        return left;
    }
    if (dfIsInfinity(right)) {
        if (dfIsZero(left)) {
            return &libgccDfInvalidResult;
        }
        right->sign = left->sign != right->sign;
        return right;
    }
    if (dfIsZero(left)) {
        left->sign = left->sign != right->sign;
        return left;
    }
    if (dfIsZero(right)) {
        right->sign = left->sign != right->sign;
        return right;
    }

    leftLow = (u64)left->fraction & 0xFFFFFFFFULL;
    leftHigh = (u64)left->fraction >> 32;
    rightLow = (u64)right->fraction & 0xFFFFFFFFULL;
    rightHigh = (u64)right->fraction >> 32;
    lowProduct = rightLow * leftLow;
    crossLeft = rightHigh * leftLow;
    crossRight = rightLow * leftHigh;
    highProduct = rightHigh * leftHigh;
    {
        u64 upperAccum = 0;
        u64 lowerAccum;
        u64 shiftedCross;
        cross = crossLeft + crossRight;
        if (cross < crossLeft) {
            upperAccum += (u64)1 << 32;
        }
        shiftedCross = (cross << 32) & 0xFFFFFFFF00000000ULL;
        lowerAccum = lowProduct + shiftedCross;
        if (lowerAccum < lowProduct) {
            upperAccum++;
        }
        upperAccum += ((cross >> 32) & 0xFFFFFFFFULL) + highProduct;
        high = upperAccum;
        low = lowerAccum;
    }

    result->normal_exp = left->normal_exp + right->normal_exp;
    result->sign = left->sign != right->sign;
    result->normal_exp += 4;
    while (high > (~(u64)0 >> 3)) {
        result->normal_exp++;
        if (high & 1) {
            low >>= 1;
            low |= (u64)1 << 63;
        }
        high >>= 1;
    }
    while (high <= (~(u64)0 >> 4)) {
        result->normal_exp--;
        high <<= 1;
        if (low & ((u64)1 << 63)) {
            high |= 1;
        }
        low <<= 1;
    }

    result->class = 3;
    result->fraction = high;
    return result;
}

f64 dpmul(f64 a, f64 b);

f64 __pack_df(const fp_number_type_df *u);

void sdfUnpackDouble(const double *x, fp_number_type_df *u);

// src: RAIDOU src/shared/sdk/libgcc/_mul_df.c dpmul
f64 dpmul(f64 a, f64 b)  {
    fp_number_type_df left;
    fp_number_type_df right;
    fp_number_type_df result;

    sdfUnpackDouble(&a, &left);
    sdfUnpackDouble(&b, &right);
    return __pack_df(dfMultiplyParts(&left, &right, &result));
}

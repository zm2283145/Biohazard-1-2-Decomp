// cc: ee-gcc2.96 -O2 -G0 -DSKIP_ASM
/* FILE 2 ONLY | libraries > open source > libgcc > libgcc_f2.c */
/* From Shin Megami Tensei III's decomp (Megami-Decomps/smt3-decomp, used with the owner's permission): src/smt3/sdk/libgcc.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a
   declaration here, and its data stays in the game's data. */

#include "sdk/common_12.h"

typedef struct fp_number_type {
    s32 class;
    s32 sign;
    s32 normal_exp;
    u32 fraction;
} fp_number_type;

void sdfUnpackFloat(const void *input, fp_number_type *number) __asm__("__unpack_f");

typedef union f32_bits {
    f32 f;
    u32 u;
    struct {
        u32 fraction : 23;
        u32 exponent : 8;
        u32 sign : 1;
    } fields;
} f32_bits;

typedef union sdfDoubleBits_t {
    double value;
    struct {
        u64 fraction : 52;
        u32 exponent : 11;
        u32 sign : 1;
    } fields;
} sdfDoubleBits_t;

typedef struct fp_number_type_df {
    s32 class;
    s32 sign;
    s32 normal_exp;
    u64 fraction;
} fp_number_type_df;

void sdfUnpackDouble(const double *x, fp_number_type_df *u) __asm__("__unpack_d");

/* Splits a float into class, sign, exponent and fraction, as the PS2's FPU sees it: a denormal is zero, and there
   is no infinity or NaN. */
// src: SMT3 src/smt3/sdk/libgcc.c sdfUnpackFloat
void sdfUnpackFloat(const void *input, fp_number_type *number)  {
    f32_bits bits;
    u32 exponent;
    u32 fraction;

    bits.f = *(const f32 *)input;
    exponent = (bits.u >> 23) & 0xFF;
    fraction = bits.u & 0x7FFFFF;
    number->sign = bits.u >> 31;
    if (exponent == 0) {
        number->class = 2;
        return;
    }
    number->normal_exp = exponent - 127;
    number->class = 3;
    number->fraction = (fraction << 7) | 0x40000000;
}

/* Splits a double into class, sign, exponent and fraction for the software double functions; a denormal is zero. */
// src: SMT3 src/smt3/sdk/libgcc.c sdfUnpackDouble
void sdfUnpackDouble(const double *x, fp_number_type_df *u)  {
    sdfDoubleBits_t input;
    u64 fraction;
    u32 exponent;

    input.value = *x;
    exponent = input.fields.exponent;
    fraction = input.fields.fraction;
    u->sign = input.fields.sign;
    if (exponent == 0) {
        u->class = 2;
    } else if (exponent == 0x7FF) {
        u->normal_exp = 0x3FF;
        if (fraction == 0) {
            u->class = 4;
            u->fraction = (u64)1 << 60;
        } else {
            if (fraction & ((u64)1 << 51)) {
                u->class = 1;
            } else {
                u->class = 0;
            }
            u->fraction = fraction;
        }
    } else {
        fraction = (fraction << 8) | ((u64)1 << 60);
        u->normal_exp = exponent - 0x3FF;
        u->class = 3;
        u->fraction = fraction;
    }
}

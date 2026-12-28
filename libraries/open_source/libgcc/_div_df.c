// cc: ee-gcc2.96 -O2 -G0 -DASM_ROOT -DVERSION_ -DSKIP_ASM -fdata-sections
/* BOTH GAMES | libraries > open source > libgcc > _div_df.c */
/* From Raidou's decomp (Megami-Decomps/raidou-decomp, used with the author's permission): src/shared/sdk/libgcc/_div_df.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define __pack_df __pack_d
#define libgccDfInvalidResult __thenan_df
#define sdfUnpackDouble __unpack_d
#include "libgcc/common_10.h"
#include "libgcc/sdk_libgcc_2.h"

typedef struct fp_number_type_df {
    s32 class;
    s32 sign;
    s32 normal_exp;
    long fraction;
} fp_number_type_df;

extern void sdfUnpackDouble(const double *value, fp_number_type_df *parts);
extern f64 __pack_df(const fp_number_type_df *parts);
extern const fp_number_type_df libgccDfInvalidResult;

static inline s32 dfIsNaN(const fp_number_type_df *number) {
    return (u32)number->class < 2;
}

static inline s32 dfIsZero(const fp_number_type_df *number) {
    return number->class == 2;
}

static inline s32 dfIsInfinity(const fp_number_type_df *number) {
    return number->class == 4;
}

static inline const fp_number_type_df *dfDivideParts(fp_number_type_df *numerator,
                                                    fp_number_type_df *denominator) {
    u64 remainder;
    u64 divisor;
    u64 quotient;
    u64 bit;

    if (dfIsNaN(numerator)) return numerator;
    if (dfIsNaN(denominator)) return denominator;
    numerator->sign ^= denominator->sign;
    if (dfIsInfinity(numerator) || dfIsZero(numerator)) {
        if (numerator->class == denominator->class) return &libgccDfInvalidResult;
        return numerator;
    }
    if (dfIsInfinity(denominator)) {
        numerator->fraction = 0;
        numerator->normal_exp = 0;
        return numerator;
    }
    if (dfIsZero(denominator)) {
        numerator->class = 4;
        return numerator;
    }
    numerator->normal_exp -= denominator->normal_exp;
    remainder = (u64)numerator->fraction;
    divisor = (u64)denominator->fraction;
    if (remainder < divisor) {
        numerator->normal_exp--;
        remainder <<= 1;
    }
    bit = 1ULL << 60;
    quotient = 0;
    while (bit != 0) {
        u64 nextRemainder;

        if (remainder >= divisor) {
            remainder -= divisor;
            quotient |= bit;
        }
        nextRemainder = remainder << 1;
        bit >>= 1;
        remainder = nextRemainder;
    }
    numerator->fraction = quotient;
    return numerator;
}

// src: RAIDOU src/shared/sdk/libgcc/_div_df.c dpdiv
f64 dpdiv(f64 a, f64 b) {
    fp_number_type_df numerator;
    fp_number_type_df denominator;
    const fp_number_type_df *result;

    sdfUnpackDouble(&a, &numerator);
    sdfUnpackDouble(&b, &denominator);
    result = dfDivideParts(&numerator, &denominator);
    return __pack_df(result);
}

#ifdef VERSION_F2
unsigned int __tbl___thenan_df_f2_0[24] __asm__("__thenan_df") __attribute__((section(".data.__thenan_df"))) = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x306D6F72U, 0x4D4F523AU, 0x00524556U, 0x00000000U, 0x47656373U, 0x66654473U,
    0x70736944U, 0x3A766E45U, 0x20746F4EU, 0x70707573U, 0x2074726FU, 0x70736964U,
    0x6D79616CU, 0x2065646FU, 0x20726F66U, 0x78257830U, 0x000A2121U, 0x00000000U,
};
#else
unsigned int __tbl___thenan_df_f1_0[24] __asm__("__thenan_df") __attribute__((section(".data.__thenan_df"))) = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x306D6F72U, 0x4D4F523AU, 0x00524556U, 0x00000000U, 0x47656373U, 0x66654473U,
    0x70736944U, 0x3A766E45U, 0x20746F4EU, 0x70707573U, 0x2074726FU, 0x70736964U,
    0x6D79616CU, 0x2065646FU, 0x20726F66U, 0x78257830U, 0x000A2121U, 0x00000000U,
};
#endif

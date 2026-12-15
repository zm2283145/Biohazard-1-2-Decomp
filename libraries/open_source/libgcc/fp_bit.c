// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > libgcc > fp_bit.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/libgcc/fp_bit.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "libgcc/fp_bit.h"
#include "libgcc/softfloat.h"

// src: DW4 src/libgcc/fp_bit.c __pack_f
FLO_type __pack_f(fp_number_type *src)  {
    FLO_union_type dst;
    fractype fraction = src->fraction.ll;
    int sign = src->sign;
    int exp = 0;

    if (iszero(src)) {
        exp = 0;
        fraction = 0;
    } else if (fraction == 0) {
        exp = 0;
    } else {
        if (src->normal_exp < NORMAL_EXPMIN) {
            exp = 0;
            fraction = 0;
        } else if (src->normal_exp > EXPBIAS + 1
                   || (src->normal_exp == EXPBIAS + 1 && fraction >= IMPLICIT_2)) {
            exp = EXPMAX;
            fraction = 0;
        } else {
            exp = src->normal_exp + EXPBIAS;
            fraction >>= NGARDS;
        }
    }
    dst.bits.fraction = fraction;
    dst.bits.exp = exp;
    dst.bits.sign = sign;
    return dst.value;
}

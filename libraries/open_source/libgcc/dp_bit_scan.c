// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > libgcc > dp_bit_scan.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/libgcc/dp_bit.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "libgcc/dp_bit.h"
#include "libgcc/softfloat.h"

void __unpack_d(FLO_union_type *src, fp_number_type *dst);

int __fpcmp_parts_d(fp_number_type *a, fp_number_type *b);

// src: DW4 src/libgcc/dp_bit.c dpcmp
SItype dpcmp(FLO_type arg_a, FLO_type arg_b)  {
    fp_number_type a;
    fp_number_type b;

    __unpack_d((FLO_union_type *)&arg_a, &a);
    __unpack_d((FLO_union_type *)&arg_b, &b);
    return __fpcmp_parts_d(&a, &b);
}

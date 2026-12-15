// cc: ee-gcc2.96 -O2 -G0 -g
/* BOTH GAMES | libraries > open source > libgcc > run6_donor_fixunssfdi.c */
/* libgcc2's float to unsigned 64-bit conversion, as Syphon Filter's decomp has it (syphon-filter-decomp, used with
   the author's permission): src/lib/libgcc/libgcc.c. -g: the retail libgcc was assembled without delay-slot
   swapping. */

typedef unsigned int USItype;
typedef unsigned long UDItype;
typedef float SFtype;
typedef double DFtype;

#define WORD_SIZE (sizeof(int) * 8)
#define HIGH_WORD_COEFF (((UDItype)1) << WORD_SIZE)

/* Converts a float to an unsigned 64-bit integer through double, one 32-bit half at a time; negatives give 0. */
// src: SYPHON src/lib/libgcc/libgcc.c __fixunssfdi
UDItype __fixunssfdi(SFtype original_a) {
    DFtype a = original_a;
    DFtype b;
    UDItype v;

    if (a < 0) {
        return 0;
    }
    b = (a / HIGH_WORD_COEFF);
    v = (USItype)b;
    v <<= WORD_SIZE;
    a -= (DFtype)v;
    if (a < 0) {
        v -= (USItype)(-a);
    } else {
        v += (USItype)a;
    }
    return v;
}

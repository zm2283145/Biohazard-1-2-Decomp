// cc: ee-gcc2.96 -O2 -G0 -g3
/* FILE 1 ONLY | libraries > cri > system > UTY_MulDivRound_f1.c */
/* CRI utilities: a multiplication and a division, rounded.
   From a matched decomp.me scratch (decomp.me/scratch/IeX9K). */

typedef int Sint32;
typedef double Float64;

Float64 floor(Float64);

/* value * factor / divident, rounded to the nearest; the largest or smallest number, by sign, when divident is 0. */
// src: DECOMPME IeX9K.c UTY_MulDivRound
Sint32 UTY_MulDivRound(Sint32 value, Sint32 factor, Sint32 divident) {
    Float64 result;

    if (divident == 0) {
        return ((value ^ factor) >= 0) ? 0x7FFFFFFF : 0x80000000;
    }

    result =  (((Float64)value * (Float64)factor) / divident) + 0.5;
    result = floor(result);
    return result;
}

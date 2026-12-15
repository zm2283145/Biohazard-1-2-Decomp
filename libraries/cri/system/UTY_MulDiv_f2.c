// cc: ee-gcc2.96 -O2 -g3
/* FILE 2 ONLY | libraries > cri > system > UTY_MulDiv_f2.c */
/* CRI utilities: a multiplication and a division without overflow.
   From a matched decomp.me scratch (decomp.me/scratch/Cuit8). */

typedef int Sint32;
typedef long int Sint64;

/* value * factor / divident; the largest or smallest number, by sign, when divident is 0. */
// src: DECOMPME Cuit8.c UTY_MulDiv
Sint32 UTY_MulDiv(Sint32 value, Sint32 factor, Sint32 divident) {
    if (divident == 0) {
        return ((value ^ factor) < 0) ? 0x80000000 : 0x7FFFFFFF;
    }
    return ((Sint64)value * (Sint64)factor) / (Sint64)divident;
}

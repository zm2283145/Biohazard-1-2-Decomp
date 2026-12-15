// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > system > cmptime.c */
/* CRI utilities: comparing two times.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cmptime.c. */

/* Compares two times given as fractions: 0 when num0/den0 is later than num1/den1, otherwise 1. */
// src: DW4 src/cri/cmptime.c UTY_CmpTime
int UTY_CmpTime(int num0, int den0, int num1, int den1) {
    long long x = (long long)num0 * den1;
    long long y = (long long)num1 * den0;

    if (y < x) {
        return 0;
    }
    return 1;
}

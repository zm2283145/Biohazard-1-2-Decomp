// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXKEY_Finish.c */
/* CRI ADX keys (SKG): ending the library.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c. */
#define ADXKEY_Finish SKG_Finish
#define adxkey_init_cnt skg_init_count

extern int adxkey_init_cnt;

/* Counts one user of the library less; returns 0. */
// src: DW4 src/cri/adxenc.c ADXKEY_Finish
int ADXKEY_Finish(void) {
    adxkey_init_cnt -= 1;
    return 0;
}

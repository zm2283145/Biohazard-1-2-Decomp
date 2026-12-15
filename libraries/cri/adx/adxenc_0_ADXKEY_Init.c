// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXKEY_Init.c */
/* CRI ADX keys (SKG): starting the library.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c. */
#define ADXKEY_Init increment_adxb_key_module_reference_word_without_setup
#define adxkey_init_cnt skg_init_count

extern int adxkey_init_cnt;

/* Counts one more user of the library; returns 0. */
// src: DW4 src/cri/adxenc.c ADXKEY_Init
int ADXKEY_Init(void) {
    adxkey_init_cnt += 1;
    return 0;
}

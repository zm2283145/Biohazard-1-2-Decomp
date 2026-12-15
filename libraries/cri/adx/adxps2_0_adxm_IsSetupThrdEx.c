// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_adxm_IsSetupThrdEx.c */
/* CRI ADX on the PS2: whether the two user threads are there.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#define adxm_usridle_mode adxm_init_ex

extern int adxm_usridle_mode;

/* Whether ADXM_SetupThrdEx made the threads, so that there are user vertical sync and user idle threads. */
// src: DW4 src/cri/adxps2.c adxm_IsSetupThrdEx
int adxm_IsSetupThrdEx(void) {
    return adxm_usridle_mode;
}

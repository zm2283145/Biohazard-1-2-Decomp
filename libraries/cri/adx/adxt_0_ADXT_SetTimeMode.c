// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_SetTimeMode.c */
/* CRI ADX player: what the time is counted by.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"

enum AdxtTmode {
    ADXT_TMODE_STD = 0,
    ADXT_TMODE_NTSC = 1,
    ADXT_TMODE_PAL = 2
};

extern int adxt_time_mode;
extern int adxt_time_unit;

#ifndef VERSION_F2
int adxt_time_mode = 0;
#endif

unsigned int adxt_dbg_time_sw[12] = {
    0x00000001U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

/* Sets what the time is counted by (AdxtTmode): samples, or vertical syncs at 59.94 or 50 a second. */
// src: DW4 src/cri/adxt.c ADXT_SetTimeMode
void ADXT_SetTimeMode(int mode) {
    if (mode == ADXT_TMODE_NTSC) {
        adxt_time_unit = 5994;
    } else if (mode == ADXT_TMODE_PAL) {
        adxt_time_unit = 5000;
    }
    adxt_time_mode = mode;
}

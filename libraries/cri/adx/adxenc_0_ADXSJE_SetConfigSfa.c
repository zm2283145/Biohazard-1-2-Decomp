// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXSJE_SetConfigSfa.c */
/* CRI ADX encoder (ADXSJE): the settings for sound in a Sofdec movie.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c. */
#include "cri/adxenc.h"

/* Sets the channels, the sample rate and the sample count, and the 284-byte header movie sound has. */
// src: DW4 src/cri/adxenc.c ADXSJE_SetConfigSfa
void ADXSJE_SetConfigSfa(AdxEnc *e, int nch, int sfreq, int nsmpl) {
    ADXSJE_SetNumChan(e, nch);
    ADXSJE_SetSfreq(e, sfreq);
    ADXSJE_SetTotalNumSmpl(e, nsmpl);
    ADXSJE_SetHdInfoSize(e, 284);
}

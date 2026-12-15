// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxsjd_scan2.c */
/* CRI ADX stream decoder (ADXSJD): starting the library, the channels and the output bits.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxsjd.c. */
#define adxsjd_objs adxsjd_obj
#include "cri/adxb_ob.h" /* Outbreak's layout */
#include "cri/adxsjd_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"

extern AdxSjdObj adxsjd_objs[ADXSJD_MAX_OBJ];

/* Starts the ADX decoder library and clears the stream decoders. */
// src: DW4 src/cri/adxsjd.c ADXSJD_Init
void ADXSJD_Init(void) {
    ADXB_Init();
    memset(adxsjd_objs, 0, sizeof(adxsjd_objs));
}

/* How many channels the sound has. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetNumChan
int ADXSJD_GetNumChan(AdxSjdObj *sjd) {
    return ADXB_GetNumChan(sjd->adxb);
}

/* The bits per decoded sample. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetOutBps
int ADXSJD_GetOutBps(AdxSjdObj *sjd) {
    return ADXB_GetOutBps(sjd->adxb);
}

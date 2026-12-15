// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > adxt_7.c */
/* CRI M2V movie decoder hooks: the picture header values.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/m2v_ob.h" /* Outbreak's layout */

extern void (*m2vapi_GetPicAtr)(M2vObj *hn, M2vPicAtr *picatr);

/* Copies out the header values of the picture, when the M2V decoder is installed. */
// src: DW4 src/cri/adxt.c ADXT_DetachAhx
void M2V_GetPicAtr(M2vObj *hn, M2vPicAtr *picatr) {
    if (m2vapi_GetPicAtr != 0) {
        m2vapi_GetPicAtr(hn, picatr);
    }
}

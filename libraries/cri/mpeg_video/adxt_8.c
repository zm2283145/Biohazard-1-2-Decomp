// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > adxt_8.c */
/* CRI M2V movie decoder hooks: the bit rate.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/m2v_ob.h" /* Outbreak's layout */

extern void (*m2vapi_GetBitRate)(M2vObj *hn, int *bit_rate);

/* Gives the bit rate of the movie, when the M2V decoder is installed. */
// src: DW4 src/cri/adxt.c ADXT_DetachAhx
void M2V_GetBitRate(M2vObj *hn, int *bit_rate) {
    if (m2vapi_GetBitRate != 0) {
        m2vapi_GetBitRate(hn, bit_rate);
    }
}

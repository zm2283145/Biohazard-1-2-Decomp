// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_MWSFSVR_IsEndDec.c */
/* CRI Sofdec server: whether decoding has ended.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c. */
#include "cri/sfd_ob.h" /* Outbreak's layout */

/* Whether no Sofdec handle is playing. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVR_IsEndDec
int MWSFSVR_IsEndDec(void) {
    return SFD_GetSvrStat() != 1;
}

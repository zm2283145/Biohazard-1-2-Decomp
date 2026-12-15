// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > adxt_10.c */
/* CRI M2V movie decoder hooks: the link flags.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/m2v_ob.h" /* Outbreak's layout */

extern void (*m2vapi_GetLinkFlg)(M2vObj *hn, int *closed_gop, int *broken_link);

/* Reads whether the picture group is closed and whether its link is broken, when the M2V decoder is installed. */
// src: DW4 src/cri/adxt.c ADXT_DetachAhx
void M2V_GetLinkFlg(M2vObj *hn, int *closed_gop, int *broken_link) {
    if (m2vapi_GetLinkFlg != 0) {
        m2vapi_GetLinkFlg(hn, closed_gop, broken_link);
    }
}

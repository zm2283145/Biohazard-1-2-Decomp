// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfdusr_f2.c */
/* CRI Sofdec audio output: its ended flag.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdusr.c. */
#define SFTRN_SetTermFlg func_00177920
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Marks the audio output as ended once its input buffer has ended. */
// src: DW4 src/cri/sfdusr.c sfaoap_ChkTermFlg
void sfaoap_ChkTermFlg(SfdPly *h) {
    if (SFTRN_GetTermFlg(h, 7) != 1 && SFBUF_GetTermFlg(h, h->trn[7].bufIn) == 1) {
        SFTRN_SetTermFlg(h, 7, 1);
    }
}

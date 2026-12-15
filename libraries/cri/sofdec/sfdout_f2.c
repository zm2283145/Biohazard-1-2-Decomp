// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfdout_f2.c */
/* CRI Sofdec video output: its prepared and ended flags.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdout.c. */
#define SFTRN_SetTermFlg func_00177920
#define sfvom_IsPrepEnd Sofdec_return_one_output_admission_leaf_178ED8_candidate
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#define SFOUT_SLOT 6

int sfvom_IsTerm(SfdPly *hn);
int sfvom_IsPrepEnd(SfdPly *hn);

/* Marks the video output as ended once its input buffer has ended and sfvom_IsTerm agrees. */
// src: DW4 src/cri/sfdout.c sfvom_ChkTermFlg
void sfvom_ChkTermFlg(SfdPly *hn) {
    if (SFTRN_GetTermFlg(hn, SFOUT_SLOT) != 1 && SFBUF_GetTermFlg(hn, hn->trn[SFOUT_SLOT].bufIn) == 1
        && sfvom_IsTerm(hn) != 0) {
        SFTRN_SetTermFlg(hn, SFOUT_SLOT, 1);
    }
}

/* Marks the video output as prepared once its input buffer is prepared and sfvom_IsPrepEnd agrees. */
// src: DW4 src/cri/sfdout.c sfvom_ChkPrepFlg
void sfvom_ChkPrepFlg(SfdPly *hn) {
    if (SFTRN_GetPrepFlg(hn, SFOUT_SLOT) != 1 && SFBUF_GetPrepFlg(hn, hn->trn[SFOUT_SLOT].bufIn) == 1
        && sfvom_IsPrepEnd(hn) != 0) {
        SFTRN_SetPrepFlg(hn, SFOUT_SLOT, 1);
    }
}

// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > sfadx_scan3.c */
/* CRI Sofdec audio element (ADX): its server step.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfadx.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sfadxt_HeadDecCallBack(SfdPly *h);
int sfadxt_SupplyData(SfdPly *h, int *out);
void sfadxt_ChkPrepFlg(SfdPly *h);
void sfadxt_ChkTermFlg(SfdPly *h, int flag);
int sfadxt_GetTermDst(SfdPly *h);
void sfadxt_SetAdxtHd(SfdPly *h);
void sfadxt_SetSvrFreq(SfdPly *h);

/* One server step of the audio: moves data on, updates the prepared and ended marks and reads the header's values.
   Nothing when the movie plays no audio or the audio has ended. */
// src: DW4 src/cri/sfadx.c sfadxt_ExecServerSub
int sfadxt_ExecServerSub(SfdPly *h) {
    int out;
    int r;
    if (SFSET_GetCond(h, SFD_COND_AUDIO) == 0) {
        return 0;
    }
    if (sfadxt_GetTermDst(h) == 1) {
        return 0;
    }
    r = sfadxt_SupplyData(h, &out);
    sfadxt_ChkPrepFlg(h);
    sfadxt_ChkTermFlg(h, out);
    sfadxt_SetAdxtHd(h);
    sfadxt_SetSvrFreq(h);
    sfadxt_HeadDecCallBack(h);
    return r;
}

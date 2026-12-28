// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 2 ONLY | libraries > cri > sofdec > mwsffrm_f2.c */
/* CRI Sofdec player: frame sync and frames not shown.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsffrm.c. */
#define E2010801_mwPlyGetFrmSync_inv_hn f2_D_002274A0
#define E202231_mwPlyGetNumSkipDisp_inv_hn D_00227610
#define mwPlyGetFrmSync func_0015D4E0
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

extern char E2010801_mwPlyGetFrmSync_inv_hn[];
extern char E202231_mwPlyGetNumSkipDisp_inv_hn[];

int MWSFD_GetFrmSync(MwsfdPly *ply);

char f2_D_002274A0[48] = "E2010801: mwPlyGetFrmSync: handle is invalid.";

char E202231_mwPlyGetNumSkipDisp_inv_hn[56] = "E202231: mwPlyGetNumSkipDisp: handle is invalid.";

/* The frame sync setting of a player. 0, after an error report, when the player handle is not valid. */
// src: DW4 src/cri/mwsffrm.c mwPlyGetFrmSync
int mwPlyGetFrmSync(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(E2010801_mwPlyGetFrmSync_inv_hn);
        return 0;
    }
    return MWSFD_GetFrmSync(ply);
}

/* How many decoded frames were not shown. 0, after an error report, when the player handle is not valid. */
// src: DW4 src/cri/mwsffrm.c mwPlyGetNumSkipDisp
int mwPlyGetNumSkipDisp(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(E202231_mwPlyGetNumSkipDisp_inv_hn);
        return 0;
    }
    return ply->numSkipDisp;
}

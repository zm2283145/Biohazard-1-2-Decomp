// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_MWSFSVR_IsSvrBdrHndl.c */
/* CRI Sofdec server: whether it is out of a player.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */


int MWSFSVR_GetHnMwplySvrFlg(MwsfdPly *ply);

char D_002221F0[56] = "E2011101: MWSFSVR_IsSvrBdrHndl: handle is invalid.";

/* Whether the server is out of the player. 0, after an error report, when the player handle is not valid. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVR_IsSvrBdrHndl
int MWSFSVR_IsSvrBdrHndl(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002221F0 /* "E2011101: MWSFSVR_IsSvrBdrHndl: handle is invalid." */);
        return 0;
    }
    return MWSFSVR_GetHnMwplySvrFlg(ply) != 1;
}

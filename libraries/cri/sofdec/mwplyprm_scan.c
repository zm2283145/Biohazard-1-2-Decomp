// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_scan.c */
/* CRI Sofdec player: the volume and two shortcuts of the decoder.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

char D_00221338[48] = "E1122605 mwSfdSetOutVol: handle is invalid.";

/* Sets the decoder's condition 3, the fast half-pixel mode. */
// src: DW4 src/cri/mwplyprm.c mwPlySetFastHalfpel
void mwPlySetFastHalfpel(MwsfdPly *ply, int value) {
    SFD_SetMpvCond(ply->sfd, 3, value);
}

extern char D_00221338[];

/* Sets the sound volume. */
// src: DW4 src/cri/mwplyprm.c mwSfdSetOutVol
void mwSfdSetOutVol(MwsfdPly *ply, int vol) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221338 /* "E1122605 mwSfdSetOutVol: handle is invalid." */);
        return;
    }
    MWSFRNA_SetOutVol(ply, vol);
}

/* With on at 1, only I pictures are decoded. */
// src: DW4 src/cri/mwplyprm.c mwPlySetIpicOnly
void mwPlySetIpicOnly(MwsfdPly *ply, int on) {
    void *sfd = ply->sfd;

    if (on == 1) {
        SFD_SetMpvCond(sfd, 4, 1);
        return;
    }
    SFD_SetMpvCond(sfd, 4, 0);
}

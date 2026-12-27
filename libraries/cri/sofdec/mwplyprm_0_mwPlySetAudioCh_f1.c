// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 1 ONLY | libraries > cri > sofdec > mwplyprm_0_mwPlySetAudioCh_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

char D_00221050[48] = "E1122616 mwPlySetAudioCh: handle is invalid.";

char D_00221080[40] = "E10911A mwPlySetAudioCh: Invalid ch no.";

/* Chooses the audio channel to play. */
// src: DW4 src/cri/mwplyprm.c mwPlySetAudioCh
void mwPlySetAudioCh(MwsfdPly *ply, int ch)  {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221050 /* "E1122616 mwPlySetAudioCh: handle is invalid." */);
        return;
    }
    if (SFD_SetAudioCh(ply->sfd, ch) != 0) {
        MWSFSVM_Error(D_00221080 /* "E10911A mwPlySetAudioCh: Invalid ch no." */);
        return; /* match: the explicit return makes this call a tail jump */
    }
}

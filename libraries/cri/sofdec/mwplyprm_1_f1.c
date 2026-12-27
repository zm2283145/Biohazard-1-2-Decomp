// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 1 ONLY | libraries > cri > sofdec > mwplyprm_1_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define SFD_SetAudioCh SFD_SetVideoCh
#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

void * MWSFD_GetAdxtHn__as_MWSFRNA_GetOutVol(MwsfdPly *ply) __asm__("MWSFRNA_GetOutVol");


/* mwSfdGetOutVol in Outbreak: returns the movie's sound volume, or 0 for an invalid player. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetAdxtHn
void *mwPlyGetAdxtHn(MwsfdPly *ply) __asm__("mwSfdGetOutVol");

char D_002210D8[48] = "E2080601 mwPlySetVideoCh: handle is invalid.";

char D_00221108[48] = "E2080602 mwPlySetVideoCh: Invalid ch no.";

char D_00221368[48] = "E1122606 mwSfdGetOutVol: handle is invalid.";

void *mwPlyGetAdxtHn(MwsfdPly *ply)  {
    if (!MWSFD_IsEnableHndl(ply)) {
        MWSFSVM_Error(D_00221368 /* "E1122606 mwSfdGetOutVol: handle is invalid." */);
        return 0;
    }
    return MWSFD_GetAdxtHn__as_MWSFRNA_GetOutVol(ply);
}

extern char D_002210D8[];

extern char D_00221108[];

/* mwPlySetVideoCh in Outbreak: chooses the video channel to play. */
// src: DW4 src/cri/mwplyprm.c mwPlySetAudioCh
void mwPlySetAudioCh(MwsfdPly *ply, int ch) __asm__("mwPlySetVideoCh");

void mwPlySetAudioCh(MwsfdPly *ply, int ch)  {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002210D8 /* "E2080601 mwPlySetVideoCh: handle is invalid." */);
        return;
    }
    if (SFD_SetAudioCh(ply->sfd, ch) != 0) {
        MWSFSVM_Error(D_00221108 /* "E2080602 mwPlySetVideoCh: Invalid ch no." */);
        return; /* match: the explicit return makes this call a tail jump */
    }
}

// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > sfdply_0_SFD_SetAudioCh_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/sfdply.h"

int SFD_SetCond__as_SFSET_SetCond(void *sfd, int index, int value) __asm__("SFSET_SetCond");

/* Chooses the audio channel (condition 30); an invalid handle is an error. */
// src: DW4 src/cri/sfdply.c SFD_SetAudioCh
int SFD_SetAudioCh(void *sfd, int value)  {
    SfdPly *h = sfd;
    if (SFLIB_CheckHn(h) != 0) {
        return sfd_ReportError(0, 0xFF000145);
    }
    SFD_SetCond__as_SFSET_SetCond(h, 30, value);
    return 0;
}

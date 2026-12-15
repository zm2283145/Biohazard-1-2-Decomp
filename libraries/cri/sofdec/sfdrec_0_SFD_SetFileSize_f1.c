// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > sfdrec_0_SFD_SetFileSize_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/sfd_ob.h" /* Outbreak's layout */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mwply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

int sfsee_UpdateEByteRate(SfdPly *hn);

/* Stores the movie's file size in the seek record, if there is one, and updates the byte rate estimate. */
// src: DW4 src/cri/sfdrec.c SFD_SetFileSize
int SFD_SetFileSize(void *sfd, int value)  {
    SfdPly *hn = sfd;
    SfdRec *record;
    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000159);
    }
    record = hn->see.rec;
    if (record == 0) {
        return 0;
    }
    record->fsize = value;
    sfsee_UpdateEByteRate(hn);
    return 0;
}

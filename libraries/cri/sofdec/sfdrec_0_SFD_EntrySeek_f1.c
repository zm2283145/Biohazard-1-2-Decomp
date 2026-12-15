// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > sfdrec_0_SFD_EntrySeek_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/sfd_ob.h" /* Outbreak's layout */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mwply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

/* Gives the handle the record its seeks use; an invalid handle is an error. */
// src: DW4 src/cri/sfdrec.c SFD_EntrySeek
int SFD_EntrySeek(void *sfd, SfdRec *rec)  {
    SfdPly *h = sfd;
    if (SFLIB_CheckHn(h) != 0) {
        return sfd_ReportError(0, 0xFF000151);
    }
    h->see.rec = rec;
    return 0;
}

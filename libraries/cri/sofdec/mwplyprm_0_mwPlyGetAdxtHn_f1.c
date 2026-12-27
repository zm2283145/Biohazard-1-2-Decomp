// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 1 ONLY | libraries > cri > sofdec > mwplyprm_0_mwPlyGetAdxtHn_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/cri_mwsfd.h"

void *MWSFD_GetAdxtHn(MwsfdPly *ply);

char D_00220F88[48] = "E1122639: mwPlyGetAdxtHn: handle is invalid.";

/* Returns the ADXT handle that plays the movie's sound, or 0 for an invalid player. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetAdxtHn
void *mwPlyGetAdxtHn(MwsfdPly *ply)  {
    if (!MWSFD_IsEnableHndl(ply)) {
        MWSFSVM_Error(D_00220F88 /* "E1122639: mwPlyGetAdxtHn: handle is invalid." */);
        return 0;
    }
    return MWSFD_GetAdxtHn(ply);
}

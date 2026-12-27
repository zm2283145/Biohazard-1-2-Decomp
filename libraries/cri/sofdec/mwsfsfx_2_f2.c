// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 2 ONLY | libraries > cri > sofdec > mwsfsfx_2_f2.c */
/* CRI Sofdec effects: colour adjustment, frame types and largest alpha value.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsfx.c. */
#define MWSFD_SetMaxAlpha func_00162108
#define SFX_GetTypeDivField func_0017D348
#include "cri/sfx_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */


void *MWSFSFX_GetSfxHn(MwsfdPly *ply);

char D_00228928[48] = "E304162: MWSFD_GetMaxAlpha: handle is invalid.";

/* Sets the movie's colour adjustment. */
// src: DW4 src/cri/mwsfsfx.c MWSFSFX_SetColAdj
void MWSFSFX_SetColAdj(MwsfdPly *ply, int value) {
    SFX_SetColAdj(ply->sfx, value);
}

/* Whether the movie's user data marks the frame as divided fields. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_IsFrmDivField
int MWSFD_IsFrmDivField(MwsfdPly *ply) {
    return SFX_GetTypeDivField(ply->sfx);
}

/* Sets the largest alpha value a movie's frames get. Reports an error when the player handle is not valid. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_SetMaxAlpha
void MWSFD_SetMaxAlpha(MwsfdPly *ply, int value) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        /* @bug: the report names MWSFD_GetMaxAlpha, not this function. */
        MWSFSVM_Error(D_00228928 /* "E304162: MWSFD_GetMaxAlpha: handle is invalid." */);
        return;
    }
    SFX_SetMaxAlpha(MWSFSFX_GetSfxHn(ply), value);
}

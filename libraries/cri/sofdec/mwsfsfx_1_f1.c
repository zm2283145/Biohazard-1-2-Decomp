// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 1 ONLY | libraries > cri > sofdec > mwsfsfx_1_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsfx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define SFX_MakeTblZ16 SFX_MakeTblZ32
#include "cri/sfx.h"
#include "cri/cri_mwsfd.h"

void *MWSFSFX_GetSfxHn(MwsfdPly *ply);

void mwsfsfx_CnvFrmInfToSfx(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm);



/* MWSFD_MakeTblZ32 in Outbreak: builds the 32-bit Z table from a decoded movie frame. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_MakeTblZ16
void MWSFD_MakeTblZ16(MwsfdPly *ply, MwsfdFrm *frm) __asm__("MWSFD_MakeTblZ32");

char D_00221BE8[48] = "E202285: MWSFD_MakeTblZ32: handle is invalid.";

char D_00221C18[48] = "E202286: MWSFD_MakeTblZ32: getfrm is failed.";

void MWSFD_MakeTblZ16(MwsfdPly *ply, MwsfdFrm *frm)  {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221BE8 /* "E202285: MWSFD_MakeTblZ32: handle is invalid." */);
        return;
    }
    if (frm->bufadr == 0) {
        MWSFSVM_Error(D_00221C18 /* "E202286: MWSFD_MakeTblZ32: getfrm is failed." */);
        return;
    }
    sfx = MWSFSFX_GetSfxHn(ply);
    mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
    SFX_MakeTblZ16(sfx, &prm);
}

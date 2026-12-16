// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsfx_scan3.c */
/* CRI Sofdec effects: setting the composition mode, reading the luminance key.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsfx.c. */
#include "cri/sfx_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

const char D_002218A0[] = "E201214: mwPlyFxSetCompoMode: handle is invalid.";
const char D_002218D8[] = "E204011: mwPlyFxSetCompoMode: COMPO_Z needs setting in MWPLY Creation.";
const char D_00221920[] = "E204012: mwPlyFxSetCompoMode: COMPO_AUTO needs setting in MWPLY Creation.";

void *MWSFSFX_GetSfxHn(MwsfdPly *ply);

/* Sets the composition mode of the movie's frames. Reports an error when the player handle is not valid, or when the
   mode needs the movie's additional information and the player was made without it. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxSetCompoMode
void mwPlyFxSetCompoMode(MwsfdPly *ply, int mode) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002218A0 /* "E201214: mwPlyFxSetCompoMode: handle is invalid." */);
        return;
    }
    if (ply->addInfSj == 0) {
        if (mode == 0x101) {
            MWSFSVM_Error(D_002218D8 /* "E204011: mwPlyFxSetCompoMode: COMPO_Z needs setting in MWPLY Creation." */);
            return;
        }
        if (mode == 0) {
            MWSFSVM_Error(D_00221920 /* "E204012: mwPlyFxSetCompoMode: COMPO_AUTO needs setting in MWPLY Creation." */);
            return;
        }
    }
    MWSFSFX_SetCompoMode(ply, mode);
}

/* The luminance key of a movie's alpha: its two limits, and the key as 1 only when it is 1. */
/* match: the do while (0) keeps the load of b behind the comparison, and the enum type of the key keeps its store apart
   from the int ones; without either, instructions change places. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxGetLumiPrm
void mwPlyFxGetLumiPrm(MwsfdPly *ply, int *first, int *second, MwsfdLumiKey *flag) {
    int a;
    int b;
    int c;
    MwsfdLumiKey fl;

    SFX_GetALumiPrm(MWSFSFX_GetSfxHn(ply), &a, &b, &c);
    do {
        fl = c;
        if (fl != 1) {
            fl = 0;
        }
        *first = a;
        *flag = fl;
        *second = b;
    } while (0);
}

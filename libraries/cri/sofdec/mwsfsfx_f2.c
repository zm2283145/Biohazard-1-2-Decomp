// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 2 ONLY | libraries > cri > sofdec > mwsfsfx_f2.c */
/* CRI Sofdec effects: composition mode, output Z values, Z tables and largest alpha value.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsfx.c. */
#define MWSFD_GetMaxAlpha func_00162170
#define MWSFD_MakeTblZ16 func_00161C10
#define MWSFD_MakeTblZ32 func_00161CB0
#define SFX_GetCompoMode func_0017CF10 /* the shared sfxa_1.c uses this name; the link finds its address here */
#define mwPlyFxGetCompoMode func_001611D8
#define mwPlyFxGetOutZoffset func_00161510
#define mwPlyFxGetOutZscale func_00161448
#define mwPlyFxSetOutZoffset func_001614A8
#define mwPlyFxSetOutZscale func_001613E0
#include "cri/sfx_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */


void *MWSFSFX_GetSfxHn(MwsfdPly *ply);
void mwsfsfx_CnvFrmInfToSfx(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm);

char D_00228570[56] = "E2011915: mwPlyFxGetCompoMode: handle is invalid.";

char D_00228658[56] = "E2011919: mwPlyFxGetOutZscale: handle is invalid.";

char D_00228690[56] = "E2011920: mwPlyFxSetOutZoffset: handle is invalid.";

char D_002286C8[56] = "E2011921: mwPlyFxGetOutZoffset: handle is invalid.";

char D_00228788[48] = "E202283: MWSFD_MakeTblZ16: handle is invalid.";

char D_002287B8[48] = "E202284: MWSFD_MakeTblZ16: getfrm is failed.";

char D_002287E8[48] = "E202285: MWSFD_MakeTblZ32: handle is invalid.";

char D_00228818[48] = "E202286: MWSFD_MakeTblZ32: getfrm is failed.";

char D_00228958[48] = "E304161: MWSFD_GetMaxAlpha: handle is invalid.";

char D_00228620[56] = "E2011918: mwPlyFxSetOutZscale: handle is invalid.";

/* The composition mode of the movie's frames. 0, after an error report, when the player handle is not valid. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxGetCompoMode
int mwPlyFxGetCompoMode(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00228570 /* "E2011915: mwPlyFxGetCompoMode: handle is invalid." */);
        return 0;
    }
    return SFX_GetCompoMode(MWSFSFX_GetSfxHn(ply));
}

/* Sets the scale of a movie's output Z values. Reports an error when the player handle is not valid. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxSetOutZscale
void mwPlyFxSetOutZscale(MwsfdPly *ply, int value) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00228620 /* "E2011918: mwPlyFxSetOutZscale: handle is invalid." */);
        return;
    }
    SFX_SetOutZscale(MWSFSFX_GetSfxHn(ply), value);
}

/* The scale of a movie's output Z values. 0, after an error report, when the player handle is not valid. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxGetOutZscale
int mwPlyFxGetOutZscale(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00228658 /* "E2011919: mwPlyFxGetOutZscale: handle is invalid." */);
        return 0;
    }
    return SFX_GetOutZscale(MWSFSFX_GetSfxHn(ply));
}

/* Sets the offset of a movie's output Z values. Reports an error when the player handle is not valid. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxSetOutZoffset
void mwPlyFxSetOutZoffset(MwsfdPly *ply, int value) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00228690 /* "E2011920: mwPlyFxSetOutZoffset: handle is invalid." */);
        return;
    }
    SFX_SetOutZoffset(MWSFSFX_GetSfxHn(ply), value);
}

/* The offset of a movie's output Z values. 0, after an error report, when the player handle is not valid. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxGetOutZoffset
int mwPlyFxGetOutZoffset(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002286C8 /* "E2011921: mwPlyFxGetOutZoffset: handle is invalid." */);
        return 0;
    }
    return SFX_GetOutZoffset(MWSFSFX_GetSfxHn(ply));
}

/* Builds the 16-bit Z table from a decoded movie frame. Reports an error when the player handle is not valid or the
   frame has no picture. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_MakeTblZ16
void MWSFD_MakeTblZ16(MwsfdPly *ply, MwsfdFrm *frm) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00228788 /* "E202283: MWSFD_MakeTblZ16: handle is invalid." */);
        return;
    }
    if (frm->bufadr == 0) {
        MWSFSVM_Error(D_002287B8 /* "E202284: MWSFD_MakeTblZ16: getfrm is failed." */);
        return;
    }
    sfx = MWSFSFX_GetSfxHn(ply);
    mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
    SFX_MakeTblZ16(sfx, &prm);
}

/* Builds the 32-bit Z table from a decoded movie frame. Reports an error when the player handle is not valid or the
   frame has no picture. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_MakeTblZ32
void MWSFD_MakeTblZ32(MwsfdPly *ply, MwsfdFrm *frm) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002287E8 /* "E202285: MWSFD_MakeTblZ32: handle is invalid." */);
        return;
    }
    if (frm->bufadr == 0) {
        MWSFSVM_Error(D_00228818 /* "E202286: MWSFD_MakeTblZ32: getfrm is failed." */);
        return;
    }
    sfx = MWSFSFX_GetSfxHn(ply);
    mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
    SFX_MakeTblZ32(sfx, &prm);
}

/* The largest alpha value a movie's frames get. 0, after an error report, when the player handle is not valid. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_GetMaxAlpha
int MWSFD_GetMaxAlpha(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00228958 /* "E304161: MWSFD_GetMaxAlpha: handle is invalid." */);
        return 0;
    }
    return SFX_GetMaxAlpha(MWSFSFX_GetSfxHn(ply));
}

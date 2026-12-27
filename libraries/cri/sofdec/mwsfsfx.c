// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwsfsfx.c */
/* CRI Sofdec effects: frame conversion records, output buffer, composition mode, Z values and luminance key.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsfx.c. */
#include "cri/sfx_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

extern char D_00221A20[];
extern char D_00221A58[];
extern char D_00221A90[];
extern char D_00221AC8[];
extern char D_00221B88[];
extern char D_00221BB8[];
extern char D_00221970[];

int mwsfsfx_CnvFrmFmtTypeToSfx(unsigned int format);
void mwsfsfx_SetYcc420plnInfToSfx(MwsfdFrm *frm, SfxFrame *prm);
int mwsfsfx_SetNfrm(MwsfdFrm *frm, SfxFrame *prm);
void mwsfsfx_SetSfxBufInf(SfxPlane *plane, int addr, int pitch, int height);
void mwsfsfx_SetSfxInfTag(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm);
void mwsfsfx_SetPicFmtToSfx(MwsfdPly *ply, SfxFrame *prm);
void MWSFSFX_SetOutBufSize(MwsfdPly *ply, int a, int b, int c);
void *MWSFSFX_GetSfxHn(MwsfdPly *ply);
void mwsfsfx_CnvFrmInfToSfx(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm);

char D_00221528[40] = "E201184 : MwsfdBufFmt value is invalid.";

char D_002215A0[32] = "E301274 : chromapos is invalid.";

#ifndef VERSION_F2
char D_00221970[56] = "E2011915: mwPlyFxGetCompoMode: handle is invalid.";
#endif

char D_002219A8[64] = "E307092: mwPlyFxGetOutBufPitchHeight: handle is invalid.";

char D_002219E8[56] = "E306091: MWSFSFX_SetOutBufSize: handle is invalid.";

#ifndef VERSION_F2
char D_00221A20[56] = "E2011918: mwPlyFxSetOutZscale: handle is invalid.";

char D_00221A58[56] = "E2011919: mwPlyFxGetOutZscale: handle is invalid.";

char D_00221A90[56] = "E2011920: mwPlyFxSetOutZoffset: handle is invalid.";

char D_00221AC8[56] = "E2011921: mwPlyFxGetOutZoffset: handle is invalid.";

char D_00221B88[48] = "E202283: MWSFD_MakeTblZ16: handle is invalid.";

char D_00221BB8[48] = "E202284: MWSFD_MakeTblZ16: getfrm is failed.";
#endif

/* The work memory an effects handle needs; the same for every picture size. */
// src: DW4 src/cri/mwsfsfx.c MWSFSFX_CalcHnWorkSiz
int MWSFSFX_CalcHnWorkSiz(int width, int height) {
    return 6175;
}

/* Creates the effects handle of a player in its work memory. */
// src: DW4 src/cri/mwsfsfx.c MWSFSFX_Create
SfxHn *MWSFSFX_Create(int work, int wksize, int a2, int a3) {
    return SFX_Create(work, wksize, a2, a3);
}

/* Frees an effects handle. */
// src: DW4 src/cri/mwsfsfx.c MWSFSFX_Destroy
void MWSFSFX_Destroy(void *sfx) {
    SFX_Destroy(sfx);
}

/* Fills an effects frame record from the player's frame. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_CnvFrmInfToSfx
void MWSFD_CnvFrmInfToSfx(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm) {
    mwsfsfx_CnvFrmInfToSfx(ply, frm, prm);
}

/* Fills an effects frame record from the player's frame: the buffer format, the planes, the frame number, the tag block
   and the picture format. */
// src: DW4 src/cri/mwsfsfx.c mwsfsfx_CnvFrmInfToSfx
void mwsfsfx_CnvFrmInfToSfx(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm) {
    prm->frmfmt = mwsfsfx_CnvFrmFmtTypeToSfx(frm->buffmt);
    mwsfsfx_SetYcc420plnInfToSfx(frm, prm);
    mwsfsfx_SetNfrm(frm, prm);
    mwsfsfx_SetSfxInfTag(ply, frm, prm);
    mwsfsfx_SetPicFmtToSfx(ply, prm);
}

/* The effects library's number for a frame buffer format; reports any other value and takes it as 3. */
// src: DW4 src/cri/mwsfsfx.c mwsfsfx_CnvFrmFmtTypeToSfx
int mwsfsfx_CnvFrmFmtTypeToSfx(unsigned int format) {
    int result;

    switch (format) {
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    default:
        MWSFSVM_Error(D_00221528 /* "E201184 : MwsfdBufFmt value is invalid." */);
        result = 3;
        break;
    }
    return result;
}

/* Gives the effects frame its size and its picture: one plane, or the three planes of format 3. */
// src: DW4 src/cri/mwsfsfx.c mwsfsfx_SetYcc420plnInfToSfx
void mwsfsfx_SetYcc420plnInfToSfx(MwsfdFrm *frm, SfxFrame *prm) {
    MwsfdPlanes out;
    int width = frm->width;
    int height = frm->height;
    int mode = frm->buffmt;

    prm->width = width;
    prm->height = height;
    if (mode != 3) {
        mwsfsfx_SetSfxBufInf(&prm->plane[0], (int)frm->bufadr, width, height);
        return;
    }
    mwPlyCalcYccPlane((int)frm->bufadr, width, height, &out);
    mwsfsfx_SetSfxBufInf(&prm->plane[0], (int)out.addr0, out.stride0, height);
    mwsfsfx_SetSfxBufInf(&prm->plane[1], (int)out.addr1, out.stride1, height);
    mwsfsfx_SetSfxBufInf(&prm->plane[2], (int)out.addr2, out.stride2, height);
}

/* Hands on the frame's number in its file. */
// src: DW4 src/cri/mwsfsfx.c mwsfsfx_SetNfrm
int mwsfsfx_SetNfrm(MwsfdFrm *frm, SfxFrame *prm) {
    return prm->fno = frm->fno_per_file;
}

/* Sets a plane's address, pitch and height. */
// src: DW4 src/cri/mwsfsfx.c mwsfsfx_SetSfxBufInf
void mwsfsfx_SetSfxBufInf(SfxPlane *plane, int addr, int pitch, int height) {
    plane->addr = addr;
    plane->pitch = pitch;
    plane->height = height;
}

/* The effects library's number for a chroma position; reports any other value and takes it as 1. */
// src: DW4 src/cri/mwsfsfx.c mwsfsfx_CnvChromaPosToSfx
int mwsfsfx_CnvChromaPosToSfx(MwsfdChromaPos position) {
    int result = 1;

    switch (position) {
    case 0:
        result = 0;
        break;
    case 1:
        result = 1;
        break;
    default:
        MWSFSVM_Error(D_002215A0 /* "E301274 : chromapos is invalid." */);
        break;
    }
    return result;
}

/* Sets the movie's colour adjustment. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_SetColAdj
void MWSFD_SetColAdj(MwsfdPly *ply, int value) {
    MWSFSFX_SetColAdj(ply, value);
}

/* Sets the size of the output buffer by its pitch in bytes and its height. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxSetOutBufPitchHeight
void mwPlyFxSetOutBufPitchHeight(MwsfdPly *ply, int a, int b) {
    MWSFSFX_SetOutBufSize(ply, a, b, 0);
}

/* The size of the output buffer as last set. Reports an error when the player handle is not valid. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxGetOutBufPitchHeight
void mwPlyFxGetOutBufPitchHeight(MwsfdPly *ply, int *width, int *height) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002219A8 /* "E307092: mwPlyFxGetOutBufPitchHeight: handle is invalid." */);
        return;
    }
    SFX_GetOutBufSize(MWSFSFX_GetSfxHn(ply), width, height);
}

/* Sets the size of the output buffer; the same code as mwPlyFxSetOutBufPitchHeight. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxSetOutBufSize
void mwPlyFxSetOutBufSize(MwsfdPly *ply, int a, int b) {
    MWSFSFX_SetOutBufSize(ply, a, b, 0);
}

/* The size of the output buffer as last set. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxGetOutBufSize
void mwPlyFxGetOutBufSize(MwsfdPly *ply, int *width, int *height) {
    mwPlyFxGetOutBufPitchHeight(ply, width, height);
}

/* Sets the size of the output buffer and the unit of its width: 1 pixels, 0 bytes. Reports an error when the player
   handle is not valid. */
// src: DW4 src/cri/mwsfsfx.c MWSFSFX_SetOutBufSize
void MWSFSFX_SetOutBufSize(MwsfdPly *ply, int a, int b, int c) {
    void *sfx;

    if (!MWSFD_IsEnableHndl(ply)) {
        MWSFSVM_Error(D_002219E8 /* "E306091: MWSFSFX_SetOutBufSize: handle is invalid." */);
        return;
    }
    sfx = MWSFSFX_GetSfxHn(ply);
    SFX_SetOutBufSize(sfx, a, b);
    SFX_SetUnitWidth(sfx, c);
}

/* Sets the scale of a movie's output Z values. Reports an error when the player handle is not valid. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxSetOutZscale
void mwPlyFxSetOutZscale(MwsfdPly *ply, int value) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221A20 /* "E2011918: mwPlyFxSetOutZscale: handle is invalid." */);
        return;
    }
    SFX_SetOutZscale(MWSFSFX_GetSfxHn(ply), value);
}

/* The scale of a movie's output Z values. 0, after an error report, when the player handle is not valid. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxGetOutZscale
int mwPlyFxGetOutZscale(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221A58 /* "E2011919: mwPlyFxGetOutZscale: handle is invalid." */);
        return 0;
    }
    return SFX_GetOutZscale(MWSFSFX_GetSfxHn(ply));
}

/* Sets the offset of a movie's output Z values. Reports an error when the player handle is not valid. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxSetOutZoffset
void mwPlyFxSetOutZoffset(MwsfdPly *ply, int value) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221A90 /* "E2011920: mwPlyFxSetOutZoffset: handle is invalid." */);
        return;
    }
    SFX_SetOutZoffset(MWSFSFX_GetSfxHn(ply), value);
}

/* The offset of a movie's output Z values. 0, after an error report, when the player handle is not valid. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxGetOutZoffset
int mwPlyFxGetOutZoffset(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221AC8 /* "E2011921: mwPlyFxGetOutZoffset: handle is invalid." */);
        return 0;
    }
    return SFX_GetOutZoffset(MWSFSFX_GetSfxHn(ply));
}

/* Whether the player was made for a plain video stream (type 2), which carries no tags. */
// src: DW4 src/cri/mwsfsfx.c mwsftag_IsPlayM1V
int mwsftag_IsPlayM1V(MwsfdPly *ply) {
    return ply->cre.type == 2;
}

/* Whether a player made with these parameters reads the movie's additional information. */
// src: DW4 src/cri/mwsfsfx.c MWSFTAG_IsUseAinfSj
int MWSFTAG_IsUseAinfSj(MwsfdCreInf *cre) {
    int result;

    switch (cre->addInfMode) {
    case 0:
    case 0x101:
        result = 1;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

/* The range of Z values of a frame. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_GetZfrmRange
void MWSFD_GetZfrmRange(MwsfdPly *ply, MwsfdFrm *frm, int *first, int *second) {
    SfxFrame prm;
    void *sfx = MWSFSFX_GetSfxHn(ply);

    mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
    SFX_GetZfrmRange(sfx, &prm, first, second);
}

/* Sets the luminance key of a movie's alpha: its two limits and the key. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxSetLumiPrm
void mwPlyFxSetLumiPrm(MwsfdPly *ply, int a, int b, int mode) {
    SFX_SetALumiPrm(MWSFSFX_GetSfxHn(ply), a, b, mode == 1);
}

/* Builds the 16-bit Z table from a decoded movie frame. Reports an error when the player handle is not valid or the
   frame has no picture. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_MakeTblZ16
void MWSFD_MakeTblZ16(MwsfdPly *ply, MwsfdFrm *frm) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221B88 /* "E202283: MWSFD_MakeTblZ16: handle is invalid." */);
        return;
    }
    if (frm->bufadr == 0) {
        MWSFSVM_Error(D_00221BB8 /* "E202284: MWSFD_MakeTblZ16: getfrm is failed." */);
        return;
    }
    sfx = MWSFSFX_GetSfxHn(ply);
    mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
    SFX_MakeTblZ16(sfx, &prm);
}

/* The composition mode of the movie's frames. 0, after an error report, when the player handle is not valid. The same
   code as DW4's MWSFD_GetMaxAlpha. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_GetMaxAlpha
int mwPlyFxGetCompoMode(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221970 /* "E2011915: mwPlyFxGetCompoMode: handle is invalid." */);
        return 0;
    }
    return SFX_GetCompoMode(MWSFSFX_GetSfxHn(ply));
}

/* Sets the composition mode of the movie's frames; the same code as DW4's MWSFD_SetZTblCbFn. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_SetZTblCbFn
void MWSFSFX_SetCompoMode(MwsfdPly *ply, int mode) {
    SFX_SetCompoMode(MWSFSFX_GetSfxHn(ply), mode);
}

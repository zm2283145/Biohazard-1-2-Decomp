// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwsfsfx_scan2.c */
/* CRI Sofdec effects: converting decoded frames to the output formats, and the effects handle's settings.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsfx.c. */
#ifdef VERSION_F2   /* File 2's names for these */
#define SFX_GetTypeInterlace func_0017D388
#define SFX_GetTypeCcs func_0017D368
#define D_002215C0 f2_D_002281C0
#define D_002215F8 D_002281F8
#define D_00221630 D_00228230
#define D_00221668 D_00228268
#define D_00221708 D_00228308
#define D_00221740 f2_D_00228340
#define D_00221778 D_00228378
#define D_002217B0 D_002283B0
#define D_00221C48 D_00221C48
#define D_00221C80 f2_D_00228880
#define D_00221CB8 D_00221CB8
#define D_00221CF0 D_00221CF0
#endif
#include "cri/sfx_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

extern char D_002215C0[], D_002215F8[];
extern char D_00221630[], D_00221668[];
extern char D_00221698[], D_002216D0[];
extern char D_00221708[], D_00221740[];
extern char D_00221778[], D_002217B0[];
extern char D_00221C48[], D_00221C80[], D_00221CB8[], D_00221CF0[];

void mwsfsfx_CnvFrmInfToSfx(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm);
void SFX_CnvFrmARGB8888(SfxHn *hn, SfxFrame *frm, void *buf);
void SFX_CnvFrmYUV422(SfxHn *hn, SfxFrame *frm, void *buf);
void SFX_CnvFrmY84C44(SfxHn *hn, SfxFrame *frm, void *ybuf, void *cbuf);
void SFX_CnvFrmARGB8888Mb(SfxHn *hn, SfxFrame *frm, void *buf);
void SFX_CnvFrmRGB888(SfxHn *hn, SfxFrame *frm, void *buf);
int SFX_GetTypeInterlace(SfxHn *hn);
void SFX_CnvFrmClipARGB8888(SfxHn *sfx, SfxFrame *prm, void *out, int x, int y, int w, int h);
void SFX_CnvFrmClipYUV422(SfxHn *sfx, SfxFrame *prm, void *out, int x, int y, int w, int h);

#ifndef VERSION_F2
char D_002215C0[56] = "E201195: mwPlyFxCnvFrmARGB8888: handle is invalid.";

char D_002215F8[56] = "E201196: mwPlyFxCnvFrmARGB8888: getfrm is failed.";

char D_00221630[56] = "E201197: mwPlyFxCnvFrmYUV422: handle is invalid.";

char D_00221668[48] = "E201198: mwPlyFxCnvFrmYUV422: getfrm is failed.";
#endif

char D_00221698[56] = "E201199: mwPlyFxCnvFrmYUV422: handle is invalid.";

char D_002216D0[56] = "E2011910: mwPlyFxCnvFrmYUV422: getfrm is failed.";

#ifdef VERSION_F2
char E2011911_mwPlyFxCnvFrmZ16_inv_hn[32] = "E2011911: mwPlyFxCnvFrmZ16: hand";
#else
char D_00221708[56] = "E212176: mwPlyFxCnvFrmMbARGB8888: handle is invalid.";

char D_00221740[56] = "E212177: mwPlyFxCnvFrmMbARGB8888: getfrm is failed.";

char D_00221778[56] = "E301284: mwPlyFxCnvFrmRGB888: handle is invalid.";

char D_002217B0[48] = "E301285: mwPlyFxCnvFrmRGB888: getfrm is failed.";

char E2011911_mwPlyFxCnvFrmZ16_inv_hn[48] = "E2011911: mwPlyFxCnvFrmZ16: handle is invalid.";
#endif

char E2011912_mwPlyFxCnvFrmZ16_no_frm[48] = "E2011912: mwPlyFxCnvFrmZ16: getfrm is failed.";

char E2011913_mwPlyFxCnvFrmZ32_inv_hn[48] = "E2011913: mwPlyFxCnvFrmZ32: handle is invalid.";

char E2011914_mwPlyFxCnvFrmZ32_no_frm[48] = "E2011914: mwPlyFxCnvFrmZ32: getfrm is failed.";

#ifdef VERSION_F2
char f2_D_002281C0[56] = "E201195: mwPlyFxCnvFrmARGB8888: handle is invalid.";

char D_002281F8[56] = "E201196: mwPlyFxCnvFrmARGB8888: getfrm is failed.";

char D_00228230[56] = "E201197: mwPlyFxCnvFrmYUV422: handle is invalid.";

char D_00228268[48] = "E201198: mwPlyFxCnvFrmYUV422: getfrm is failed.";

char D_00228308[56] = "E212176: mwPlyFxCnvFrmMbARGB8888: handle is invalid.";

char f2_D_00228340[56] = "E212177: mwPlyFxCnvFrmMbARGB8888: getfrm is failed.";

char D_00228378[56] = "E301284: mwPlyFxCnvFrmRGB888: handle is invalid.";

char D_002283B0[48] = "E301285: mwPlyFxCnvFrmRGB888: getfrm is failed.";
#endif

char D_00221C48[56] = "E306165: MWSFD_CnvFrmClipARGB8888: handle is invalid.";

#ifdef VERSION_F2
char f2_D_00228880[56] = "E306166: MWSFD_CnvFrmClipARGB8888: getfrm is failed.";
#else
char D_00221C80[56] = "E306166: MWSFD_CnvFrmClipARGB8888: getfrm is failed.";
#endif

char D_00221CB8[56] = "E306167: MWSFD_CnvFrmClipYUV422: handle is invalid.";

char D_00221CF0[56] = "E306168: MWSFD_CnvFrmClipYUV422: getfrm is failed.";

#ifdef VERSION_F2
char f2_D_00228400[16] = "le is invalid.";
#endif

/* The player's effects handle. */
// src: DW4 src/cri/mwsfsfx.c MWSFSFX_GetSfxHn
void *MWSFSFX_GetSfxHn(MwsfdPly *ply) {
    return ply->sfx;
}

/* Sets the player's effects handle. */
// src: DW4 src/cri/mwsfsfx.c MWSFSFX_SetSfxHn
void MWSFSFX_SetSfxHn(MwsfdPly *ply, void *sfx) {
    ply->sfx = sfx;
}

/* Sets one of the effects handle's conversion tables. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_SetSfxCnvTbl
void MWSFD_SetSfxCnvTbl(MwsfdPly *ply, int index, int value) {
    SFX_SetCnvTable(ply->sfx, index, value);
}

/* One of the effects handle's conversion tables. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_GetSfxCnvTbl
int MWSFD_GetSfxCnvTbl(MwsfdPly *ply, int index) {
    return SFX_GetCnvTable(ply->sfx, index);
}

/* Converts a frame from mwPlyGetCurFrm to 16-bit Z values. Reports an error when the player handle is not valid or the
   frame has no picture; so do the other converters in this file. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxCnvFrmZ16
void mwPlyFxCnvFrmZ16(MwsfdPly *ply, MwsfdFrm *frm, int arg) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(E2011911_mwPlyFxCnvFrmZ16_inv_hn);
    } else if (frm->bufadr == 0) {
        MWSFSVM_Error(E2011912_mwPlyFxCnvFrmZ16_no_frm);
    } else {
        sfx = MWSFSFX_GetSfxHn(ply);
        mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
        SFX_CnvFrmZ16(sfx, &prm, arg);
    }
}

/* Converts a frame to 32-bit Z values. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxCnvFrmZ32
void mwPlyFxCnvFrmZ32(MwsfdPly *ply, MwsfdFrm *frm, int arg) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(E2011913_mwPlyFxCnvFrmZ32_inv_hn);
    } else if (frm->bufadr == 0) {
        MWSFSVM_Error(E2011914_mwPlyFxCnvFrmZ32_no_frm);
    } else {
        sfx = MWSFSFX_GetSfxHn(ply);
        mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
        SFX_CnvFrmZ32(sfx, &prm, arg);
    }
}

/* Converts a frame to 32-bit colour. */
// src: RE4 CubeEvil4 src/lib/mwsfx_ARGB8888PLN.c mwPlyFxCnvFrmARGB8888
void mwPlyFxCnvFrmARGB8888(MwsfdPly *ply, MwsfdFrm *frm, void *buf) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002215C0 /* "E201195: mwPlyFxCnvFrmARGB8888: handle is invalid." */);
    } else if (frm->bufadr == 0) {
        MWSFSVM_Error(D_002215F8 /* "E201196: mwPlyFxCnvFrmARGB8888: getfrm is failed." */);
    } else {
        sfx = MWSFSFX_GetSfxHn(ply);
        mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
        SFX_CnvFrmARGB8888(sfx, &prm, buf);
    }
}

/* Converts a frame to YUV 4:2:2. */
void mwPlyFxCnvFrmYUV422(MwsfdPly *ply, MwsfdFrm *frm, void *buf) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221630 /* "E201197: mwPlyFxCnvFrmYUV422: handle is invalid." */);
    } else if (frm->bufadr == 0) {
        MWSFSVM_Error(D_00221668 /* "E201198: mwPlyFxCnvFrmYUV422: getfrm is failed." */);
    } else {
        sfx = MWSFSFX_GetSfxHn(ply);
        mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
        SFX_CnvFrmYUV422(sfx, &prm, buf);
    }
}

/* Converts a frame to two buffers, 8-bit luminance and 4+4-bit chroma. */
// src: RE4 CubeEvil4 src/lib/mwsfx_Y84C44.c mwPlyFxCnvFrmY84C44
void mwPlyFxCnvFrmY84C44(MwsfdPly *ply, MwsfdFrm *frm, void *ybuf, void *cbuf) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        /* @bug: both reports name mwPlyFxCnvFrmYUV422, not this function. */
        MWSFSVM_Error(D_00221698 /* "E201199: mwPlyFxCnvFrmYUV422: handle is invalid." */);
        return;
    }
    if (frm->bufadr == 0) {
        MWSFSVM_Error(D_002216D0 /* "E2011910: mwPlyFxCnvFrmYUV422: getfrm is failed." */);
        return;
    }
    sfx = MWSFSFX_GetSfxHn(ply);
    mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
    SFX_CnvFrmY84C44(sfx, &prm, ybuf, cbuf);
}

/* Converts a frame to 32-bit colour, macroblock by macroblock. */
void mwPlyFxCnvFrmMbARGB8888(MwsfdPly *ply, MwsfdFrm *frm, void *buf) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221708 /* "E212176: mwPlyFxCnvFrmMbARGB8888: handle is invalid." */);
    } else if (frm->bufadr == 0) {
        MWSFSVM_Error(D_00221740 /* "E212177: mwPlyFxCnvFrmMbARGB8888: getfrm is failed." */);
    } else {
        sfx = MWSFSFX_GetSfxHn(ply);
        mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
        SFX_CnvFrmARGB8888Mb(sfx, &prm, buf);
    }
}

/* Converts a frame to 24-bit colour. */
void mwPlyFxCnvFrmRGB888(MwsfdPly *ply, MwsfdFrm *frm, void *buf) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221778 /* "E301284: mwPlyFxCnvFrmRGB888: handle is invalid." */);
    } else if (frm->bufadr == 0) {
        MWSFSVM_Error(D_002217B0 /* "E301285: mwPlyFxCnvFrmRGB888: getfrm is failed." */);
    } else {
        sfx = MWSFSFX_GetSfxHn(ply);
        mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
        SFX_CnvFrmRGB888(sfx, &prm, buf);
    }
}

/* Sets the movie's colour adjustment. */
// src: DW4 src/cri/mwsfsfx.c MWSFSFX_SetColAdj
void MWSFSFX_SetColAdj(MwsfdPly *ply, int value) {
    SFX_SetColAdj(ply->sfx, value);
}

/* The movie's colour adjustment. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_GetColAdj
int MWSFD_GetColAdj(MwsfdPly *ply) {
    return SFX_GetColAdj(ply->sfx);
}

/* Sets the near and far Z that a movie's Z values are clipped to. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxSetZclip
void mwPlyFxSetZclip(MwsfdPly *ply, float zmin, float zmax) {
    SFX_SetZclip(ply->sfx, zmin, zmax);
}

/* The near and far Z that a movie's Z values are clipped to. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxGetZclip
void mwPlyFxGetZclip(MwsfdPly *ply, float *zmin, float *zmax) {
    SFX_GetZclip(ply->sfx, zmin, zmax);
}

/* The movie's whole tag block. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_GetAinfAll
void MWSFD_GetAinfAll(MwsfdPly *ply, char **addr, int *size) {
    MwsfdAddInf *inf = &ply->addInf;

    *addr = inf->addr;
    *size = inf->size;
}

/* Hands the effects handle the user data of the current picture. */
// src: DW4 src/cri/mwsfsfx.c MWSFSFX_SetPicUsrDat
void MWSFSFX_SetPicUsrDat(MwsfdPly *ply, char *ud, int size) {
    SFX_SetPicUsrDat(ply->sfx, ud, size);
}

/* Whether the movie's user data marks the frame as CCS. */
// src: DW4 src/cri/mwsfsfx.c MWSFSFX_IsFrmCcs
int MWSFSFX_IsFrmCcs(MwsfdPly *ply) {
    return SFX_GetTypeCcs(ply->sfx);
}

/* Whether the movie's user data marks the frame as divided fields. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_IsFrmDivField
int MWSFD_IsFrmDivField(MwsfdPly *ply) {
    return SFX_GetTypeDivField(ply->sfx);
}

/* Whether the movie's user data marks the frame as CCS. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_IsFrmCcs
int MWSFD_IsFrmCcs(MwsfdPly *ply) {
    return MWSFSFX_IsFrmCcs(ply);
}

/* Sets whether the two fields of a frame are split. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_SetSplitField
void MWSFD_SetSplitField(MwsfdPly *ply, int value) {
    SFX_SetSplitField(ply->sfx, value);
}

/* Whether the two fields of a frame are split. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_GetSplitField
int MWSFD_GetSplitField(MwsfdPly *ply) {
    return SFX_GetSplitField(ply->sfx);
}

/* Sets progressive output. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_SetProgOut
void MWSFD_SetProgOut(MwsfdPly *ply, int value) {
    SFX_SetProgOut(ply->sfx, value);
}

/* Whether the output is progressive. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_GetProgOut
int MWSFD_GetProgOut(MwsfdPly *ply) {
    return SFX_GetProgOut(ply->sfx);
}

/* Whether the movie's user data marks the frame as interlaced. */
int MWSFD_IsFrmInterlace(MwsfdPly *ply) {
    return SFX_GetTypeInterlace(ply->sfx);
}

/* Converts the part of a frame (left x, top y, w by h) to 32-bit colour. */
void MWSFD_CnvFrmClipARGB8888(MwsfdPly *ply, MwsfdFrm *frm, void *out, int x, int y, int w, int h) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221C48 /* "E306165: MWSFD_CnvFrmClipARGB8888: handle is invalid." */);
    } else if (frm->bufadr == 0) {
        MWSFSVM_Error(D_00221C80 /* "E306166: MWSFD_CnvFrmClipARGB8888: getfrm is failed." */);
    } else {
        sfx = MWSFSFX_GetSfxHn(ply);
        mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
        SFX_CnvFrmClipARGB8888(sfx, &prm, out, x, y, w, h);
    }
}

/* Converts the part of a frame (left x, top y, w by h) to YUV 4:2:2. */
void MWSFD_CnvFrmClipYUV422(MwsfdPly *ply, MwsfdFrm *frm, void *out, int x, int y, int w, int h) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221CB8 /* "E306167: MWSFD_CnvFrmClipYUV422: handle is invalid." */);
    } else if (frm->bufadr == 0) {
        MWSFSVM_Error(D_00221CF0 /* "E306168: MWSFD_CnvFrmClipYUV422: getfrm is failed." */);
    } else {
        sfx = MWSFSFX_GetSfxHn(ply);
        mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
        SFX_CnvFrmClipYUV422(sfx, &prm, out, x, y, w, h);
    }
}

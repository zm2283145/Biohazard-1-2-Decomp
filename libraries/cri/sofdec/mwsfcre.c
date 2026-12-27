// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwsfcre.c */
/* CRI Sofdec player, creation: how much work memory a player needs, checking its parameters, and the user's memory
   functions.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfcre.c. */
#include "cri/cri_mwsfd.h"
#include "cri/sfmpv.h"

#define MWSFD_ADDINF_BUF_SIZE 0x20000

char E206011_MwsfdCrePrm_illigal_buffmt[96] =
    "E206011: MwsfdCrePrm: illigal buffmt.\0\0\0"
    "E301091: Internal Error: sfd_hnctrl_work is short.";

char E1122613_mwPlyCalcWorkCprmSfd_cprm_is_NULL[48] = "E1122613 mwPlyCalcWorkCprmSfd: cprm is NULL.";

char E20010703E_MWSFCRE_DestroySfd[32] = "E20010703E MWSFCRE_DestroySfd: ";

char E0203261_MWSFCRE_ResetSfdHn_SFD_Stop_failed[56] = "E0203261: MWSFCRE_ResetSfdHn: SFD_Stop() failed.";

char E0203262_MWSFCRE_ResetSfdHn_SFD_SetErrFn_failed[56] = "E0203262: MWSFCRE_ResetSfdHn: SFD_SetErrFn"
    "() failed.";

char E3012100_M1V_Decode_is_not_support_yet[48] = "E3012100: M1V Decode is not support yet.";

char E3012101_Buffer_format_is_invalid[40] = "E3012101: Buffer format is invalid.";

/* The sizes of the input buffer, the sound buffer and the decoder's work areas, from the highest bit rate, the
   number of buffered frames and the movie type. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_CalcWorkStmBuf
void mwsfcre_CalcWorkStmBuf(MwsfdCreInf *cprm, int *inBuf, int *f1, int *xBuf, int *mpv0, int *mpv1,
                              int *mpv2) {
    int nfrm = cprm->nfrm;
    int maxBps;

    if (nfrm <= 0) {
        nfrm = 1;
    }
    maxBps = cprm->maxBps;
    if (cprm->type == 2) {
        *inBuf = maxBps / 16384 * nfrm * 2048;
        *f1 = 0;
        *xBuf = 0;
        *mpv0 = 0;
        *mpv1 = 0;
        *mpv2 = 0;
    } else if (cprm->type == 3) {
        *inBuf = maxBps / 16384 * nfrm * 2048;
        *f1 = 0;
        *xBuf = maxBps / 16384 * 1024 + 2048;
        *mpv0 = 0;
        *mpv1 = 0;
        *mpv2 = 0;
    } else {
        *inBuf = maxBps / 16384 * nfrm * 2048;
        *f1 = 0;
        *xBuf = maxBps / 16384 * 1024 + 2048;
        *mpv0 = 24012;
        *mpv1 = 24332;
        *mpv2 = 33216;
    }
}

/* The size of a frame, and of its colour planes: half the width rounded up to 32, half the height. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_CalcFrmRes
void mwsfcre_CalcFrmRes(MwsfdCreInf *cprm, int *width, int *height, int *halfWidth, int *halfHeight) {
    int w = cprm->maxWidth;
    int h = cprm->maxHeight;

    *halfWidth = (w / 2 + 31) / 32 * 32;
    *halfHeight = h / 2;
    *width = w;
    *height = h;
}

void mwsfcre_CalcWorkFrmBuf(MwsfdCreInf *cprm, int *frmSize, int *picBufSize);

/* The Sofdec library's number for a frame buffer format of the player. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_ConvBufFmtFromMwsfd
int mwsfcre_ConvBufFmtFromMwsfd(int format) {
    int result;

    if (format == 1) {
        result = 1;
    } else if (format == 0) {
        result = 2;
    } else if (format == 2) {
        result = 2;
    } else if (format == 3) {
        result = 3;
    } else {
        MWSFSVM_Error(E206011_MwsfdCrePrm_illigal_buffmt);
        result = 3;
    }
    return result;
}

/* Two fixed buffer sizes (0x4000 and 0x700 bytes); returns their sum. */
// src: DW4 src/cri/mwsfcre.c mpv_GetFixedWorkSizes
int mpv_GetFixedWorkSizes(MwsfdCreInf *cprm, int *size_a, int *size_b) {
    /* match: the do/while keeps the second constant's load after the first store. */
    do {
        *size_a = 0x4000;
    } while (0);
    *size_b = 0x700;
    return *size_a + *size_b;
}

/* The bytes mwPlyCalcWorkSfd adds to allow for alignment. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_GetAlignMargin
int mwsfcre_GetAlignMargin(void) {
    return 256;
}

/* The size of the player's own work area: input, sound, decoder and frame buffers. */
// src: DW4 src/cri/mwsfcre.c mwPlyCalcWorkSfd
int mwPlyCalcWorkSfd(MwsfdCreInf *cprm) {
    int inBuf, f1, xBuf, mpv0, mpv1, mpv2;
    int frmSize, picBufSize;
    int fixedA, fixedB;
    int fixed, margin;
    int input, frames, size;

    mwsfcre_CalcWorkStmBuf(cprm, &inBuf, &f1, &xBuf, &mpv0, &mpv1, &mpv2);
    mwsfcre_CalcWorkFrmBuf(cprm, &frmSize, &picBufSize);
    fixed = mpv_GetFixedWorkSizes(cprm, &fixedA, &fixedB);
    margin = mwsfcre_GetAlignMargin();
    /* match: the input and frame sums come first; as one sum the additions are in another order. */
    input = inBuf + mpv1;
    frames = frmSize + 0x40;
    frames += picBufSize + mpv2;
    size = f1 + xBuf + mpv0;
    size += 0x40;
    size += fixed;
    size += input;
    size += frames;
    size += margin;
    return size + 0x800;
}

/* The size of the effects' work area, with a buffer for additional information if that is in use. */
// src: DW4 src/cri/mwsfcre.c mwPlyCalcWorkCompo
int mwPlyCalcWorkCompo(MwsfdCreInf *cprm) {
    int size = MWSFSFX_CalcHnWorkSiz(cprm->maxWidth, cprm->maxHeight);

    if (MWSFTAG_IsUseAinfSj(cprm) == 1) {
        size += MWSFD_ADDINF_BUF_SIZE;
    }
    return size;
}

/* The whole work memory a player with these parameters needs; 0 without parameters. */
// src: DW4 src/cri/mwsfcre.c mwPlyCalcWorkCprmSfd
int mwPlyCalcWorkCprmSfd(MwsfdCreInf *cprm) {
    int size;

    if (cprm == 0) {
        MWSFSVM_Error(E1122613_mwPlyCalcWorkCprmSfd_cprm_is_NULL);
        return 0;
    }
    size = mwPlyCalcWorkSfd(cprm);
    return size + mwPlyCalcWorkCompo(cprm);
}

void mwsfcre_AttachPicUsrBuf(MwsfdPly *ply);

/* Ends a Sofdec handle and reports an error. */
// src: DW4 src/cri/mwsfcre.c MWSFCRE_DestroySfd
void MWSFCRE_DestroySfd(void *sfd) {
    if (SFD_Destroy(sfd) != 0) {
        MWSFLIB_SetErrCode(-0x132);
        MWSFSVM_Error(E20010703E_MWSFCRE_DestroySfd);
    }
}

/* Stops the player's Sofdec handle and gives it the error function and the picture user buffer again; -1 on an
   error. */
// src: DW4 src/cri/mwsfcre.c MWSFCRE_ResetSfdHn
int MWSFCRE_ResetSfdHn(MwsfdPly *ply) {
    void *sfd = ply->sfd;

    if (SFD_Stop(sfd) != 0) {
        MWSFSVM_Error(E0203261_MWSFCRE_ResetSfdHn_SFD_Stop_failed);
        return -1;
    }
    if (SFD_SetErrFn(sfd, MWSFLIB_SfdErrFunc, ply) != 0) {
        MWSFLIB_SetErrCode(-303);
        MWSFSVM_Error(E0203262_MWSFCRE_ResetSfdHn_SFD_SetErrFn_failed);
        return -1;
    }
    mwsfcre_AttachPicUsrBuf(ply);
    return 0;
}

/* -1 when no work area is given and the user's malloc and free functions are not both set, otherwise 0. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_IsOkUsrMalloc
int mwsfcre_IsOkUsrMalloc(MwsfdCreInf *cprm) {
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();
    int result = 0;

    if (cprm->work == 0) {
        result = (work->mallocFn != 0) ? 0 : -1;
        if (work->freeFn == 0) {
            result = -1;
        }
    }
    return result;
}

/* 0 when the parameters ask for a bare MPEG-1 video stream or for an unknown buffer format. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_CheckCprm
int mwsfcre_CheckCprm(MwsfdCreInf *cprm) {
    int ok = 1;

    if (cprm->type == 2) {
        MWSFSVM_Error(E3012100_M1V_Decode_is_not_support_yet);
        ok = 0;
    }
    if ((unsigned int)cprm->bufFmt >= 3U) {
        MWSFSVM_Error(E3012101_Buffer_format_is_invalid);
        ok = 0;
    }
    return ok;
}

/* The movie type from its header: 1 for a system stream with sound, 3 for one without, 2 for a bare video stream,
   otherwise 0. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_DecideFtypeByHdrInf
int mwsfcre_DecideFtypeByHdrInf(SfdAnaInf *inf) {
    int kind = 0;

    if (inf->system == 0) {
        if (inf->video != 0) {
            if (inf->audio == 0) {
                kind = 2;
            }
        }
    } else {
        kind = (inf->audio == 0) ? 3 : 1;
    }
    return kind;
}

/* Registers the user's malloc and free functions and their argument. */
// src: DW4 src/cri/mwsfcre.c mwPlySetMallocFn
void mwPlySetMallocFn(void *(*mallocFn)(void *obj, int size), void (*freeFn)(void *obj, void *ptr),
                         void *obj) {
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();

    work->mallocFn = mallocFn;
    work->freeFn = freeFn;
    work->mallocObj = obj;
}

/* Takes memory through the user's malloc function. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_UsrMalloc
void *mwsfcre_UsrMalloc(int size) {
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();

    return work->mallocFn(work->mallocObj, size);
}

/* Nothing to do: the player's own work area is given back as a whole. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_OrgFree
void mwsfcre_OrgFree(MwsfdPly *ply, void *ptr) {
}

/* Gives memory back through the user's free function. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_UsrFree
void mwsfcre_UsrFree(void *ptr) {
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();

    work->freeFn(work->mallocObj, ptr);
}

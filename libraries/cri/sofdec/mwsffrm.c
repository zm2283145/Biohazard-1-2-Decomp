// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwsffrm.c */
/* CRI Sofdec player: frame information between the Sofdec library's form and the player's, and whether a frame is
   ready.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsffrm.c. */
#include "cri/mwply.h"
#include "cri/sfh.h"
#include "cri/sfmpv.h"
#include "cri/cri_mwsfd.h"

void mwl_convYccPlaneFromSFD(SfdPlanes *src, MwsfdPlanes *dst);
int mwl_convBufFmtToSFD(unsigned int ptype);
int mwl_convPtypeToSFD(unsigned int ptype);

char mwl_convPtypeFromSFD_Invalid_Ptype[40] = "mwl_convPtypeFromSFD : Invalid Ptype";

char mwl_convPtypeToSFD_Invalid_Ptype[40] = "mwl_convPtypeToSFD : Invalid Ptype";

char E1122618_mwPlyIsNextFrmReady_inv_hn[56] = "E1122618: mwPlyIsNextFrmReady: handle is invalid.";

/* The player's number for a frame buffer format of the Sofdec library; the two are the same. */
// src: DW4 src/cri/mwsffrm.c mwl_convBufFmtFromSFD
int mwl_convBufFmtFromSFD(unsigned int ptype) {
    int result;

    switch (ptype) {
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
        result = 3;
        break;
    }
    return result;
}

/* The player's number for a picture type of the Sofdec library; the two are the same. */
// src: DW4 src/cri/mwsffrm.c mwl_convPtypeFromSFD
int mwl_convPtypeFromSFD(unsigned int ptype) {
    int result;

    switch (ptype) {
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    case 4:
        result = 4;
        break;
    default:
        MWSFSVM_Error(mwl_convPtypeFromSFD_Invalid_Ptype);
        result = 1;
        break;
    }
    return result;
}

/* Works out where the colour planes of a frame lie, in the player's form. */
// src: DW4 src/cri/mwsffrm.c mwPlyCalcYccPlane
void mwPlyCalcYccPlane(int a, int b, int c, MwsfdPlanes *out) {
    SfdPlanes planes;

    SFD_CalcYccPlane(a, b, c, &planes);
    mwl_convYccPlaneFromSFD(&planes, out);
}

/* match: SfdFrameInfo's first twelve members as pointers; as int members the loads and stores are in another order. */
typedef struct SfdFrmInfWords {
    void *width, *height, *x_mb, *y_mb, *picType, *time, *unit, *bufFmt, *buf, *errcnt, *rcvcnt, *concat_cnt;
} SfdFrmInfWords;

/* Turns the player's frame record into the Sofdec library's frame information. */
// src: DW4 src/cri/mwsffrm.c mwl_convFrmInfToSFD
void mwl_convFrmInfToSFD(MwsfdFrm *src, SfdFrmInfWords *dst) {
    int bufadr, buffmt, width, height, x_mb, y_mb, ptype;

    bufadr = (int)src->bufadr;
    buffmt = mwl_convBufFmtToSFD(src->buffmt);
    width = src->width;
    height = src->height;
    x_mb = src->x_mb;
    y_mb = src->y_mb;
    ptype = mwl_convPtypeToSFD(src->ptype);
    dst->buf = (void *)bufadr;
    dst->bufFmt = (void *)buffmt;
    dst->width = (void *)width;
    dst->height = (void *)height;
    dst->x_mb = (void *)x_mb;
    dst->y_mb = (void *)y_mb;
    dst->picType = (void *)ptype;
    dst->time = (void *)src->time;
    dst->unit = (void *)src->tunit;
    dst->errcnt = (void *)src->errcnt;
    dst->rcvcnt = (void *)src->rcvcnt;
    dst->concat_cnt = (void *)src->concat_cnt;
}

/* The Sofdec library's number for a frame buffer format of the player; the two are the same. */
// src: DW4 src/cri/mwsffrm.c mwl_convBufFmtToSFD
int mwl_convBufFmtToSFD(unsigned int ptype) {
    int result;

    switch (ptype) {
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
        result = 3;
        break;
    }
    return result;
}

/* The Sofdec library's number for a picture type of the player; the two are the same. */
// src: DW4 src/cri/mwsffrm.c mwl_convPtypeToSFD
int mwl_convPtypeToSFD(unsigned int ptype) {
    int result;

    switch (ptype) {
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    case 4:
        result = 4;
        break;
    default:
        MWSFSVM_Error(mwl_convPtypeToSFD_Invalid_Ptype);
        result = 1;
        break;
    }
    return result;
}

/* Puts the planes of a frame in the player's form: three addresses and three strides, the colour one twice. */
// src: DW4 src/cri/mwsffrm.c mwl_convYccPlaneFromSFD
void mwl_convYccPlaneFromSFD(SfdPlanes *src, MwsfdPlanes *dst) {
    dst->addr0 = src->base;
    dst->addr1 = src->luma;
    dst->stride1 = src->chromaStride;
    dst->stride0 = src->lumaStride;
    dst->addr2 = src->chroma;
    dst->stride2 = src->chromaStride;
}

/* 1 when the frame after the current one is decoded; 0 for a bad handle. */
// src: DW4 src/cri/mwsffrm.c mwPlyIsNextFrmReady
int mwPlyIsNextFrmReady(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(E1122618_mwPlyIsNextFrmReady_inv_hn);
        return 0;
    }
    return SFD_IsNextFrmReady(mwPlyGetSfdHn(ply));
}

/* The number of frames from the movie's Sofdec header, -1 when it is not there. */
// src: DW4 src/cri/mwsffrm.c mwply_GetMuxKind1
int mwsffrm_AnalyTotalFrm(SfhHn *hdr) {
    int value;

    if (SFH_AnlyMaxFrmNum(hdr, &value) != 0) {
        return value;
    }
    return -1;
}

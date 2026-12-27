// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > sfxz_scan.c */
/* CRI SFX, depth part (SFXZ): its work, and converting a frame's depth picture to a Z buffer.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxz.c. */
#include "cri/sfx_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"

typedef struct SfxZLib {
    int nhn;
    int zbufType;   /* SFXZ_SetZbufType: 1 builds the tables straight from the 32-bit Z */
    int maxhn;
    SfxZHn hn[8];
} SfxZLib;

extern SfxZLib sfxz_work;
void sfxcnv_MakeTable(SfxHn *hn, SfxFrame *frm, unsigned int compo);
void SFXZ_SetZbufType(int value);
void sfxcnv_CnvFrmYcc420plnToZ(SfxHn *hn, SfxFrame *frm, int zbit, int arg);
void sfxcnv_CnvFrmArgb8888mbToZ(SfxHn *hn, SfxFrame *frm, int zbit, int arg);
CftZFmt sfxcnv_CnvZbitToCft(int zbit);

extern char D_00222AB0[];

char D_00222CD8[48] = "E201315: sfxcnv_CnvFrmZcmn : zclip is not set.";

char D_00222D08[56] = "E201191: SFX_CnvFrmZcmn : frmfmt is not support.";

/* Clears the depth part's work, with room for 8 handles. */
// src: DW4 src/cri/sfxz.c sfxzmv_InitLibWork
void sfxzmv_InitLibWork(void) {
    memset(&sfxz_work, 0, sizeof(SfxZLib));
    sfxz_work.maxhn = 8;
    SFXZ_SetZbufType(0);
}

/* The first free depth handle, or 0. */
/* match: the in-use word is read through a volatile pointer; the game leaves the delay slot of the loop branch
   empty. */
// src: DW4 src/cri/sfxz.c sfxzmv_SearchFreeHn
SfxZHn *sfxzmv_SearchFreeHn(void) {
    int maxhn = sfxz_work.maxhn;
    SfxZHn *tbl = sfxz_work.hn;
    volatile SfxZHn *zhn;
    int i;

    for (i = 0; i < maxhn; i++) {
        zhn = &tbl[i];
        if (zhn->used == 0) {
            return (SfxZHn *)zhn;
        }
    }
    return 0;
}

/* Converts a frame's depth picture to Z values of zbit bits at arg; an error when no depth range is set or the frame
   format has no conversion. */
// src: DW4 src/cri/sfxz.c sfxcnv_CnvFrmZcmn
void sfxcnv_CnvFrmZcmn(SfxHn *hn, SfxFrame *frm, int zbit, int arg) {
    if (hn->compo == 0) {
        hn->compo = SFXINF_GetStmInf(frm, D_00222AB0 /* "COMPO" */);
    }
    if (SFXZ_IsSetZclip(hn->zhn) != 1) {
        SFXLIB_Error(hn, frm, D_00222CD8 /* "E201315: sfxcnv_CnvFrmZcmn : zclip is not set." */);
        return;
    }
    switch (frm->frmfmt) {
    case 3:
        sfxcnv_CnvFrmYcc420plnToZ(hn, frm, zbit, arg);
        return;
    case 2:
        sfxcnv_CnvFrmArgb8888mbToZ(hn, frm, zbit, arg);
        return;
    case 1:
    default:
        SFXLIB_Error(hn, frm, D_00222D08 /* "E201191: SFX_CnvFrmZcmn : frmfmt is not support." */);
        return;
    }
}

/* Converts planar YCC: the depth picture is the lower half of the frame. */
// src: DW4 src/cri/sfxz.c sfxcnv_CnvFrmYcc420plnToZ
void sfxcnv_CnvFrmYcc420plnToZ(SfxHn *hn, SfxFrame *frm, int zbit, int arg) {
    SfxPlane *py = &frm->plane[0];
    SfxPlane *pu = &frm->plane[1];
    SfxPlane *pv = &frm->plane[2];
    CftYccPln src;
    CftImage dst;
    int pitch;
    int height;
    int ofs;

    src.rsv = 0;
    ofs = py->pitch * py->height / 2;
    src.y = (char *)py->addr + ofs;
    src.u = (char *)pu->addr + ofs / 2;
    src.v = (char *)pv->addr + ofs / 2;
    src.ypitch = py->pitch;
    src.upitch = pu->pitch;
    src.vpitch = pv->pitch;
    if (hn->width == 0) {
        pitch = py->pitch;
    } else {
        pitch = hn->width;
    }
    if (hn->height == 0) {
        height = py->height / 2;
    } else {
        height = hn->height;
    }
    dst.zfmt = sfxcnv_CnvZbitToCft(zbit);
    dst.base = (int *)arg;
    dst.stride = pitch;
    dst.lines = height;
    dst.height = py->pitch;
    dst.width = py->height / 2;
    switch (zbit) {
    case 16:
        sfxcnv_MakeTable(hn, frm, 11);
        CFT_Ycc420plnToZ16(&src, &dst, (int *)hn->tbl[0]);
        break;
    case 32:
        sfxcnv_MakeTable(hn, frm, 13);
        CFT_Ycc420plnToZ32(&src, &dst, (int *)hn->tbl[0]);
        break;
    }
}

/* Converts ARGB8888 macroblocks: only 32-bit Z has a conversion. */
// src: DW4 src/cri/sfxz.c sfxcnv_CnvFrmArgb8888mbToZ
void sfxcnv_CnvFrmArgb8888mbToZ(SfxHn *hn, SfxFrame *frm, int zbit, int arg) {
    SfxPlane *pln = &frm->plane[0];
    int width = hn->width;
    int height = hn->height;
    CftArgb8888mb src;
    CftImage dst;
    int pitch;
    int lines;

    src.addr = pln->addr;
    src.pitch = pln->pitch;
    src.height = pln->height;
    src.mbPitch = 64;
    if (width == 0) {
        pitch = pln->pitch;
    } else {
        pitch = width;
    }
    if (height == 0) {
        lines = pln->height / 2;
    } else {
        lines = height;
    }
    dst.zfmt = sfxcnv_CnvZbitToCft(zbit);
    dst.base = (int *)arg;
    dst.stride = pitch;
    dst.lines = lines;
    dst.height = pln->pitch;
    dst.width = pln->height / 2;
    switch (zbit) {
    case 16:
        break;
    case 32:
        sfxcnv_MakeTable(hn, frm, 13);
        CFT_Argb8888mbToZ32((unsigned char **)&src, &dst, (int *)hn->tbl[0]);
        break;
    }
}

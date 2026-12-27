// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > sfxz.c */
/* CRI SFX, depth part (SFXZ): its handles, the depth range and the tables from brightness to depth.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxz.c. */
#include "cri/sfx_ob.h" /* Outbreak's layout */
#include "cri/sj.h"

typedef struct SfxZLib {
    int nhn;
    int zbufType;   /* SFXZ_SetZbufType: 1 builds the tables straight from the 32-bit Z */
    int maxhn;
    SfxZHn hn[8];
} SfxZLib;

void sfxzmv_MakeZ16TblFromOrgZ32(SfxZHn *zhn, unsigned int *src, unsigned short *dst);
SfxZHn *sfxzmv_SearchFreeHn(void);
void sfxzmv_InitHn(SfxZHn *zhn);
void sfxzmv_SetTagGrp(SfxZHn *zhn);
void sfxzmv_MakeOrgZ32TblByDirect(SfxZHn *zhn, int lo, int hi, unsigned int *tbl);
int sfxzmv_IsOkZclip(float zmin, float zmax);
int SFXZ_GetZbufType(void);

extern char D_002230C8[];
extern char D_002230D0[];
extern char D_002230D8[];

char D_00222D40[48] = "E201313: sfxcnv_CnvZbitToCft : zbit is invalid.";

char D_00223118[104] = "E201314: SFXZ_SetZclip : zclip is invalid.\0\0\0\0\0\0\nCRI SUD/PS2EE Ver.0.03 Build:Jul 29 2003 15:13:53\n\0\0\0\0";

SfxZLib sfxz_work = {
    0,
    0,
    0,
    {
        { 0, 0, { 0, 0, 0 }, 0, { 0, 0, 0 }, 0, { 0, 0, 0 }, { 0, 0 }, 0.0f, 0.0f },
        { 0, 0, { 0, 0, 0 }, 0, { 0, 0, 0 }, 0, { 0, 0, 0 }, { 0, 0 }, 0.0f, 0.0f },
        { 0, 0, { 0, 0, 0 }, 0, { 0, 0, 0 }, 0, { 0, 0, 0 }, { 0, 0 }, 0.0f, 0.0f },
        { 0, 0, { 0, 0, 0 }, 0, { 0, 0, 0 }, 0, { 0, 0, 0 }, { 0, 0 }, 0.0f, 0.0f },
        { 0, 0, { 0, 0, 0 }, 0, { 0, 0, 0 }, 0, { 0, 0, 0 }, { 0, 0 }, 0.0f, 0.0f },
        { 0, 0, { 0, 0, 0 }, 0, { 0, 0, 0 }, 0, { 0, 0, 0 }, { 0, 0 }, 0.0f, 0.0f },
        { 0, 0, { 0, 0, 0 }, 0, { 0, 0, 0 }, 0, { 0, 0, 0 }, { 0, 0 }, 0.0f, 0.0f },
        { 0, 0, { 0, 0, 0 }, 0, { 0, 0, 0 }, 0, { 0, 0, 0 }, { 0, 0 }, 0.0f, 0.0f },
    },
};

/* Takes a free depth handle, or 0 when there is none. */
// src: DW4 src/cri/sfxz.c SFXZ_Create
SfxZHn *SFXZ_Create(void) {
    SfxZHn *zhn = sfxzmv_SearchFreeHn();
    if (zhn == 0) {
        return 0;
    }
    sfxzmv_InitHn(zhn);
    sfxz_work.nhn++;
    zhn->used = 1;
    return zhn;
}

/* match: the in-use word is `volatile int used` in the handle (cri/sfx_ob.h): its store keeps an empty
   delay slot after the test. See sfx.c sfx_SearchFreeHn. */
/* Frees a depth handle. */
// src: DW4 src/cri/sfxz.c SFXZ_Destroy
void SFXZ_Destroy(SfxZHn *zhn) {
    if (zhn != 0) {
        zhn->used = 0;
        sfxz_work.nhn--;
    }
}

/* Gives a handle the stream's tag block with the depth data. */
// src: DW4 src/cri/sfxz.c SFXZ_SetTagInf
void SFXZ_SetTagInf(SfxZHn *zhn, char *data, int size) {
    SfxChunk *info = &zhn->info;
    info->valid = 1;
    info->data = data;
    info->size = size;
    sfxzmv_SetTagGrp(zhn);
}

/* Finds the two groups of depth data, the header (ZMHDR) and the frames (ZMVFRM), in the tag block. */
// src: DW4 src/cri/sfxz.c sfxzmv_SetTagGrp
void sfxzmv_SetTagGrp(SfxZHn *zhn) {
    SfxChunk *hdr = &zhn->hdr;
    SfxChunk *vfrm = &zhn->vfrm;
    SfxChunk *info = &zhn->info;
    SfdSjChunk in;
    SfdSjChunk out;
    if (info->data == 0) {
        hdr->size = 0;
        hdr->valid = 1;
        hdr->data = 0;
        vfrm->valid = 1;
        vfrm->data = 0;
        vfrm->size = 0;
        return;
    }
    in.data = info->data;
    in.len = info->size;
    SJ_SearchTag(&in, D_002230C8 /* "ZMHDR" */, D_002230D0 /* "SFXINFE" */, &out);
    hdr->data = out.data;
    hdr->size = out.len;
    hdr->valid = 1;
    SJ_SearchTag(&in, D_002230D8 /* "ZMVFRM" */, D_002230D0 /* "SFXINFE" */, &out);
    vfrm->valid = 1;
    vfrm->data = out.data;
    vfrm->size = out.len;
}

/* The tag block set by SFXZ_SetTagInf; none and size 0 if there is no valid one. */
// src: DW4 src/cri/sfxz.c SFXZ_GetTagInf
void SFXZ_GetTagInf(SfxZHn *zhn, char **data, int *size) {
    SfxChunk *info = &zhn->info;

    if (info->valid != 1) {
        *data = 0;
        *size = 0;
        return;
    }
    *data = info->data;
    *size = info->size;
}

/* Makes the table from brightness to the stream's own 32-bit depth. */
// src: DW4 src/cri/sfxz.c sfxzmv_MakeOrgZTbl
void sfxzmv_MakeOrgZTbl(SfxZHn *zhn, int lo, int hi, unsigned int *tbl) {
    sfxzmv_MakeOrgZ32TblByDirect(zhn, lo, hi, tbl);
}

/* Makes the table from brightness to the stream's own 32-bit depth: 0 up to 8, then lo, even steps from lo to hi
   between 17 and 223, hi, and the farthest depth from 240 on. */
// src: DW4 src/cri/sfxz.c sfxzmv_MakeOrgZ32Tbl
void sfxzmv_MakeOrgZ32TblByDirect(SfxZHn *zhn, int lo, int hi, unsigned int *tbl) {
    int i;
    if (hi == (int)0x80000000) {
        hi = 0x7FFFFFFF;
    }
    if (lo == (int)0x80000000) {
        lo = 0x7FFFFFFF;
    }
    for (i = 8; i >= 0; i--) {
        tbl[i] = 0;
    }
    for (i = 9; i < 17; i++) {
        tbl[i] = lo;
    }
    if (lo == hi) {
        for (i = 17; i < 224; i++) {
            tbl[i] = lo;
        }
    } else {
        for (i = 17; i < 224; i++) {
            tbl[i] = (unsigned int)(hi - lo) / 207 * (i - 17) + lo;
        }
    }
    for (i = 224; i < 240; i++) {
        tbl[i] = hi;
    }
    for (i = 240; i < 256; i++) {
        tbl[i] = 0x7FFFFFFF;
    }
}
/* Makes the table from brightness to the stream's own 32-bit depth through video levels: brightness 16-235 is
   stretched to 0-255 (x 1.164), below is 0 and above 255; each entry is then the even-step depth of that level
   (the table sfxzmv_MakeOrgZ32TblByDirect makes, kept at buf + 0x400). Nothing in the game calls it. */
void func_0017D988(SfxZHn *zhn, int lo, int hi, unsigned int *buf) {
    unsigned char *lvl;
    unsigned int *tbl;
    int i;
    unsigned char *p;

    tbl = buf + 0x100;
    lvl = (unsigned char *)(buf + 0x200);

    for (i = 15, p = lvl + 15; i >= 0; i--) {
        *p-- = 0;
    }
    for (i = 16; i < 236; i++) {
        lvl[i] = (unsigned int)((i - 16) * 1.164f);
    }
    for (i = 236; i < 256; i++) {
        lvl[i] = 0xFF;
    }
    if (hi == (int)0x80000000) {
        hi = 0x7FFFFFFF;
    }
    if (lo == (int)0x80000000) {
        lo = 0x7FFFFFFF;
    }
    for (i = 8; i >= 0; i--) {
        tbl[i] = 0;
    }
    for (i = 9; i < 17; i++) {
        tbl[i] = lo;
    }
    if (lo == hi) {
        for (i = 17; i < 224; i++) {
            tbl[i] = lo;
        }
    } else {
        for (i = 17; i < 224; i++) {
            tbl[i] = (unsigned int)(hi - lo) / 207 * (i - 17) + lo;
        }
    }
    for (i = 224; i < 240; i++) {
        tbl[i] = hi;
    }
    for (i = 240; i < 256; i++) {
        tbl[i] = 0x7FFFFFFF;
    }
    for (i = 0; i < 256; i++) {
        buf[i] = tbl[lvl[i]];
    }
}


/* Turns the stream's own depths into 32-bit values of the Z buffer: scaled directly for buffer type 1, else by
   1/depth against the farthest depth set. */
// src: DW4 src/cri/sfxz.c sfxzmv_MakeZ32TblFromOrgZ32
void sfxzmv_MakeZ32TblFromOrgZ32(SfxZHn *zhn, unsigned int *src, unsigned int *dst) {
    float scale = zhn->zmax;
    int i;
    unsigned int v;
    if (SFXZ_GetZbufType() == 1) {
        for (i = 0; i < 256; i++) {
            dst[i] = (src[i] & 0x7FFFFF80) * 2;
        }
        return;
    }
    for (i = 0; i < 256; i++) {
        if (src[i] == 0) {
            src[i] = 1;
        }
        v = src[i];
        dst[i] = 16777215.0f / (scale * v / 2147483520.0f);
    }
}

/* Sets the nearest and farthest depth. */
// src: DW4 src/cri/sfxz.c SFXZ_SetZclip
void SFXZ_SetZclip(SfxZHn *zhn, float zmin, float zmax) {
    /* @bug: an invalid range is reported and then set all the same. */
    if (sfxzmv_IsOkZclip(zmin, zmax) != 1) {
        SFXLIB_Error(0, 0, D_00223118 /* "E201314: SFXZ_SetZclip : zclip is invalid." */);
    }
    zhn->zmin = zmin;
    zhn->zmax = zmax;
}

/* Whether the farthest depth lies behind the nearest. */
// src: DW4 src/cri/sfxz.c sfxzmv_IsOkZclip
int sfxzmv_IsOkZclip(float zmin, float zmax) {
    int ok;
    ok = 1;
    if (zmax <= zmin) {
        ok = 0;
    }
    if ((zmax - zmin) < -14.0f) {
        ok = 0;
    }
    return ok;
}

/* The nearest and farthest depth. */
// src: DW4 src/cri/sfxz.c SFXZ_GetZclip
void SFXZ_GetZclip(SfxZHn *zhn, float *zmin, float *zmax) {
    *zmin = zhn->zmin;
    *zmax = zhn->zmax;
}

/* Whether the depths have been set: not both are 0. */
// src: DW4 src/cri/sfxz.c SFXZ_IsSetZclip
int SFXZ_IsSetZclip(SfxZHn *zhn) {
    float a = zhn->zmin;
    float b = zhn->zmax;
    int nonzero = 1;
    if (a == 0.0f && b == 0.0f) {
        nonzero = 0;
    }
    return nonzero;
}

/* Sets the type of the Z buffer, for all handles. */
// src: DW4 src/cri/sfxz.c SFXZ_SetZbufType
void SFXZ_SetZbufType(int value) {
    sfxz_work.zbufType = value;
}

/* The type of the Z buffer. */
// src: DW4 src/cri/sfxz.c SFXZ_GetZbufType
int SFXZ_GetZbufType(void) {
    return sfxz_work.zbufType;
}

/* The colour conversion's name for a Z buffer of 16, 24 or 32 bits. */
// src: DW4 src/cri/sfxz.c sfxcnv_CnvZbitToCft
CftZFmt sfxcnv_CnvZbitToCft(int zbit) {
    CftZFmt r;
    switch ((unsigned int)zbit) {
    case 16:
        r = CFT_ZFMT_Z16;
        break;
    case 24:
        r = CFT_ZFMT_Z24;
        break;
    case 32:
        r = CFT_ZFMT_Z32;
        break;
    case 8:
    default:
        SFXLIB_Error(0, 0, D_00222D40 /* "E201313: sfxcnv_CnvZbitToCft : zbit is invalid." */);
        r = CFT_ZFMT_NONE;
        break;
    }
    return r;
}

/* Makes the table from brightness to 16-bit Z; the stream's own depths go behind it in the buffer. */
void sfxzmv_MakeCnvZ16Tbl(SfxZHn *zhn, int lo, int hi, unsigned int *tbl) {
    sfxzmv_MakeOrgZTbl(zhn, lo, hi, tbl + 0x80);
    sfxzmv_MakeZ16TblFromOrgZ32(zhn, tbl + 0x80, (void *)tbl);
}

/* The same for 32-bit Z. */
void sfxzmv_MakeCnvZ32Tbl(SfxZHn *zhn, int lo, int hi, unsigned int *tbl) {
    sfxzmv_MakeOrgZTbl(zhn, lo, hi, tbl + 0x100);
    sfxzmv_MakeZ32TblFromOrgZ32(zhn, tbl + 0x100, tbl);
}

/* Makes the table from brightness to 16-bit Z for one frame, from its range in the tag block. */
void SFXZ_MakeCnvZ16Tbl(SfxZHn *zhn, int frame, short *out) {
    int lo;
    int hi;

    *out = 0;
    SFXZ_GetZfrmRange(zhn, frame, &lo, &hi);
    sfxzmv_MakeCnvZ16Tbl(zhn, lo, hi, (unsigned int *)out);
}

/* The same for 32-bit Z. */
void SFXZ_MakeCnvZ32Tbl(SfxZHn *zhn, int frame, int *out) {
    int lo;
    int hi;

    *out = 0;
    SFXZ_GetZfrmRange(zhn, frame, &lo, &hi);
    sfxzmv_MakeCnvZ32Tbl(zhn, lo, hi, (unsigned int *)out);
}

/* Turns the stream's 32-bit depths into 16-bit Z. With the Z buffer type set to 1 it keeps the top bits; otherwise it
   maps each depth through the Z clip range as 65535 * zmax / (zmax - zmin) * (1 - zmin / z), first raising a zero
   depth to 1. DW4's leaves this case as "not support yet". */
// src: DW4 src/cri/sfxz.c sfxzmv_MakeZ16TblFromOrgZ32
void sfxzmv_MakeZ16TblFromOrgZ32(SfxZHn *zhn, unsigned int *src, unsigned short *dst) {
    float zmin = zhn->zmin;
    float zmax = zhn->zmax;
    int i;
    double dmin;
    double dmax;
    double inv;
    double a;
    double b;
    unsigned short *p;

    if (SFXZ_GetZbufType() == 1) {
        for (i = 0; i < 256; i++) {
            dst[i] = src[i] >> 15;
        }
    } else {
        p = dst;
        dmin = zmin;
        dmax = zmax;
        inv = 1.0 / (dmax - dmin);
        a = dmax * 65535.0 * inv;
        b = inv * 65535.0 * dmin * dmax;
        for (i = 0; i < 256; i++, src++, p++) {
            if (*src == 0) {
                *src = 1;
            }
            *p = a - b / (dmax * *src / 2147483647.0);
        }
    }
}

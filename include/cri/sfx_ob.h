#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* (Outbreak's layout of the SFX handles, from DW4's cri/sfx.h: no fxtype, 24 more bytes at the end. The only copy:
 * DW4's layout, once beside it as cri/sfx.h, was folded in on 2026-12-23.) */
/* CRI SFX: the frame effects of Sofdec (Z conversion, alpha and luminance keys, colour tables). */
#ifndef SFX_H
#define SFX_H

#include "cri/cft.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct SfxChunk {
    /* match: volatile, as the handles' `used` words below. sfxzmv_GetZfrmInf shows it: the game keeps the copy of
       `size` out of the delay slot of the branch that tests vfrm.valid, which this compiler does only after a
       volatile read. Every other function that includes this header compiles the same with or without it. */
    volatile int valid;
    char *data;
    int size;
} SfxChunk;

typedef struct SfxPlane {
    char *addr; /* a pointer: the compiler keeps its loads apart from the int stores around them */
    int pitch;
    int height;
    int pad12;
} SfxPlane;

typedef enum SfxChromaFmt {
    SFX_CHROMA_FMT_0,
    SFX_CHROMA_FMT_1,
    SFX_CHROMA_FMT_2,
    SFX_CHROMA_FMT_3
} SfxChromaFmt;

/* The picture format of a frame: its structure, chroma format and chroma positions. */
typedef struct SfxPicFmt {
    int pictureStructure;      /* 0 */
    SfxChromaFmt chromaFormat; /* 4 */
    int progressiveFrame;      /* 8 */
    int topFieldFirst;         /* 12 */
    int repeatFirstField;      /* 16 */
    int chromaPosH;            /* 20 */
    int chromaPosV;            /* 24 */
} SfxPicFmt;

/* A frame as SFX converts it: the buffer format, the three planes, the picture size, the frame number,
 * the tag information and the picture format. */
typedef struct SfxFrame {
    unsigned int frmfmt; /* 0 */
    SfxPlane plane[3];   /* 4 */
    int pad52[4];
    int width;           /* 68 */
    int height;          /* 72 */
    int fno;             /* 76 */
    char *tagData;       /* 80: the stream's SFXINFS tag block (SFX_GetTagInf) */
    int tagSize;         /* 84 */
    int rsv[2];          /* 88: cleared */
    SfxPicFmt fmt;       /* 96 */
    int pad120[5];
} SfxFrame;

typedef void (*SfxZCbFn)(unsigned int *, unsigned int *, float, float);

typedef struct SfxZHn {
    volatile int used;  /* 1 while in use (as MwsfdPly's, cri/mwply_ob.h) */
    int zbit;
    SfxChunk info;
    int pad20;
    SfxChunk hdr;
    int pad36;
    SfxChunk vfrm;
    int pad52[2];
    float zmin;         /* 60 (SFXZ_SetZclip and the table builders) */
    float zmax;         /* 64 */
} SfxZHn;               /* 68 bytes in Outbreak (the handle search steps by 68): DW4's callback and its argument
                           are not after the range */

typedef struct SfxaPrm {
    int mode;
    int lo;
    int hi;
} SfxaPrm;

/* An alpha handle: the parameters of the colour conversion table and the three alpha levels. */
typedef struct SfxaHn {
    volatile int used;  /* 1 while in use (as MwsfdPly's, cri/mwply_ob.h) */
    int changed;              /* the parameters differ from the last colour table built */
    SfxaPrm prm;
} SfxaHn;                     /* 20 bytes in Outbreak: no alpha levels after the parameters */

/* An SFX handle: the stream's component mode, the output layout and size, the tag block, the Z and
 * alpha handles, the conversion tables carved from the work, the picture user data and the field and
 * bottom-up switches. */
typedef struct SfxHn {        /* 144 bytes in Outbreak */
    volatile int used;  /* 1 while in use (as MwsfdPly's, cri/mwply_ob.h) */
    int compo;          /* 4: the component mode of the stream */
    int width;          /* 8: the output buffer size (no output layout, DW4's fxtype, before it) */
    int height;         /* 12 */
    int unitWidth;      /* 16: 1, the width is in pixels; 0, a byte pitch */
    SfxChunk zinf;      /* 20: the tag block */
    int pad32;
    SfxZHn *zhn;        /* 36 */
    int zscale;         /* 40 */
    int zoffset;        /* 44 */
    void *ahn;          /* 48 */
    int colAdj;         /* 52 */
    int tblPtn;         /* 56: the kind of table in tbl[0] (100: given by SFX_SetCnvTable) */
    void *tbl[4];       /* 60: four 1 KB buffers carved from the work (pointers: the converters' loads of them
                           keep their place among the int and char * stores, sfxcnv_CnvAlphFulYcc420mbToArgb8888mb) */
    int pad76[2];
    int work;           /* 84 */
    int wksize;         /* 88 */
    int sud[2];         /* 92: the picture user data and its size */
    int f100;
    int splitField;     /* 104 */
    int progOut;        /* 108 */
    int pad112;
    int cnvBottomUp;    /* 116 */
    char f120[24];
} SfxHn;

/* The conversion-table builders' view of an SFX handle. */
typedef struct SfxCnvTbl SfxCnvTbl;

typedef void (*SfxErrFn)(void *obj, char *msg);

void SFX_Init(void);
void SFX_Finish(void);
void SFX_SetErrFn(SfxErrFn fn, void *obj);
SfxHn *SFX_Create(int work, int wksize, int a2, int a3);
void SFX_Destroy(SfxHn *hn);
void SFXLIB_Error(void *obj, void *info, char *msg);
void SFX_SetCcirFx(int value);
int SFX_GetCcirFx(void);
void SFX_SetForceSplit(int value);
int SFX_GetForceSplit(void);
void SFX_SetCompoMode(SfxHn *hn, int value);
int SFX_GetCompoMode(SfxHn *hn);
void SFX_SetFxType(SfxHn *hn, int value);
int SFX_GetOutBufSize(SfxHn *hn, int *width, int *height);
void SFX_SetCnvTable(SfxHn *hn, int index, int value);
int SFX_GetCnvTable(SfxHn *hn, int index);
void SFX_SetTagInf(SfxHn *hn, char *data, int size);
void SFX_GetTagInf(SfxHn *hn, char **data, int *size);
void SFX_SetOutZscale(SfxHn *hn, int value);
int SFX_GetOutZscale(SfxHn *hn);
void SFX_SetOutZoffset(SfxHn *hn, int value);
int SFX_GetOutZoffset(SfxHn *hn);
void SFX_SetZclip(SfxHn *hn, float zmin, float zmax);
void SFX_GetZclip(SfxHn *hn, float *zmin, float *zmax);
void SFX_GetZfrmRange(SfxHn *hn, SfxFrame *frm, int *first, int *second);
void SFX_SetALumiPrm(SfxHn *hn, int lo, int hi, int mode);
void SFX_GetALumiPrm(SfxHn *hn, int *lo, int *hi, int *mode);
void SFX_SetAlp3Prm(SfxHn *hn, int a, int b, int c);
void SFX_GetAlp3Prm(SfxHn *hn, unsigned char *alpha0, unsigned char *alpha1, unsigned char *alpha2);
void SFX_SetColAdj(SfxHn *hn, int value);
int SFX_GetColAdj(SfxHn *hn);
void SFX_SetSplitField(SfxHn *hn, int value);
int SFX_GetSplitField(SfxHn *hn);
void SFX_SetProgOut(SfxHn *hn, int value);
int SFX_GetProgOut(SfxHn *hn);
void SFX_SetCnvBottomUp(SfxHn *hn, int value);
int SFX_GetCnvBottomUp(SfxHn *hn);
void sfx_ClipFrame(SfxFrame *frm, int second, int first);
void SFX_SetOutBufSize(SfxHn *hn, int width, int height);
void SFX_SetUnitWidth(SfxHn *hn, int value);
void SFX_SetMaxAlpha(SfxHn *hn, int value);
int SFX_GetMaxAlpha(SfxHn *hn);
void SFX_SetPicUsrDat(SfxHn *hn, char *ud, int size);
int SFX_GetSudVersion(SfxHn *hn);
int SFX_GetTypeDivField(SfxHn *hn);
int SFX_GetTypeCcs(SfxHn *hn);
int SFX_GetTypeIntl(SfxHn *hn);
int SFX_GetExtScan(SfxHn *hn);
int SFX_GetExtFlag(SfxHn *hn);
int SFX_GetExtVal0(SfxHn *hn);
int SFX_GetExtVal1(SfxHn *hn);
int SFX_GetExtVal2(SfxHn *hn);
int SFX_GetExtVal3(SfxHn *hn);
void SFX_SetZTblCbFn(SfxHn *hn, SfxZCbFn fn);
void SFX_SetZTblCbArg(SfxHn *hn, int arg);
void SFX_SetOptimizeSpeed(int sw);
void SFX_CnvFrmZ16(SfxHn *hn, SfxFrame *frm, int arg);
void SFX_CnvFrmZ32(SfxHn *hn, SfxFrame *frm, int arg);

int SFX_GetFxType(SfxHn *hn);
void *SFX_SetZbit(void *sfx, int zbit);
void SFX_MakeTable(SfxCnvTbl *tbl, SfxFrame *frm, unsigned int compo);
void SFX_MakeTblZ16(SfxCnvTbl *tbl, SfxFrame *frm);
void SFX_MakeTblZ32(SfxCnvTbl *tbl, SfxFrame *frm);
int SFXINF_GetStmInf(SfxFrame *frm, char *tag);

void SFXA_Init(void);
void SFXA_Finish(void);
SfxaHn *SFXA_Create(void);
void SFXA_MakeAlpLumiTbl(SfxaHn *hn, int unused, CftEntry *table);
void SFXA_MakeAlp3110Tbl(SfxaHn *hn, int unused, CftEntry *table);
void SFXA_MakeAlp3Tbl(SfxaHn *hn, int unused, CftEntry *table);
int SFXA_IsNeedUpdateLumiTbl(SfxaHn *hn);
void SFXA_SetLumiPrm(SfxaHn *hn, int lo, int hi, int mode);
void SFXA_GetLumiPrm(SfxaHn *hn, int *lo, int *hi, int *mode);
void SFXA_SetAlp3Prm(SfxaHn *hn, unsigned char alpha0, unsigned char alpha1, unsigned char alpha2);
void SFXA_GetAlp3Prm(SfxaHn *hn, unsigned char *alpha0, unsigned char *alpha1, unsigned char *alpha2);

void SFXZ_Init(void);
void SFXZ_Finish(void);
SfxZHn *SFXZ_Create(void);
void SFXZ_SetTagInf(SfxZHn *zhn, char *data, int size);
void SFXZ_GetZfrmRange(SfxZHn *zhn, int frame, int *first, int *second);
void SFXZ_SetZclip(SfxZHn *zhn, float zmin, float zmax);
void SFXZ_GetZclip(SfxZHn *zhn, float *zmin, float *zmax);
int SFXZ_IsSetZclip(SfxZHn *zhn);
void SFXZ_MakeCnvZTbl(SfxZHn *zhn, int frame, unsigned int *buf);

#ifdef __cplusplus
}
#endif

#endif

#else
/* (Outbreak's layout of the SFX handles, from DW4's cri/sfx.h: no fxtype, 24 more bytes at the end. The only copy:
 * DW4's layout, once beside it as cri/sfx.h, was folded in on 2026-12-23.) */
/* CRI SFX: the frame effects of Sofdec (Z conversion, alpha and luminance keys, colour tables). */
#ifndef SFX_H
#define SFX_H

#include "cri/cft.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct SfxChunk {
    /* match: volatile, as the handles' `used` words below. sfxzmv_GetZfrmInf shows it: the game keeps the copy of
       `size` out of the delay slot of the branch that tests vfrm.valid, which this compiler does only after a
       volatile read. Every other function that includes this header compiles the same with or without it. */
    volatile int valid;
    char *data;
    int size;
} SfxChunk;

typedef struct SfxPlane {
    char *addr; /* a pointer: the compiler keeps its loads apart from the int stores around them */
    int pitch;
    int height;
    int pad12;
} SfxPlane;

typedef enum SfxChromaFmt {
    SFX_CHROMA_FMT_0,
    SFX_CHROMA_FMT_1,
    SFX_CHROMA_FMT_2,
    SFX_CHROMA_FMT_3
} SfxChromaFmt;

/* The picture format of a frame: its structure, chroma format and chroma positions. */
typedef struct SfxPicFmt {
    int pictureStructure;      /* 0 */
    SfxChromaFmt chromaFormat; /* 4 */
    int progressiveFrame;      /* 8 */
    int topFieldFirst;         /* 12 */
    int repeatFirstField;      /* 16 */
    int chromaPosH;            /* 20 */
    int chromaPosV;            /* 24 */
} SfxPicFmt;

/* A frame as SFX converts it: the buffer format, the three planes, the picture size, the frame number,
 * the tag information and the picture format. */
typedef struct SfxFrame {
    unsigned int frmfmt; /* 0 */
    SfxPlane plane[3];   /* 4 */
    int pad52[4];
    int width;           /* 68 */
    int height;          /* 72 */
    int fno;             /* 76 */
    char *tagData;       /* 80: the stream's SFXINFS tag block (SFX_GetTagInf) */
    int tagSize;         /* 84 */
    int rsv[2];          /* 88: cleared */
    SfxPicFmt fmt;       /* 96 */
    int pad120[5];
} SfxFrame;

typedef void (*SfxZCbFn)(unsigned int *, unsigned int *, float, float);

typedef struct SfxZHn {
    volatile int used;  /* 1 while in use (as MwsfdPly's, cri/mwply_ob.h) */
    int zbit;
    SfxChunk info;
    int pad20;
    SfxChunk hdr;
    int pad36;
    SfxChunk vfrm;
    int pad52[2];
    float zmin;         /* 60 (SFXZ_SetZclip and the table builders) */
    float zmax;         /* 64 */
} SfxZHn;               /* 68 bytes in Outbreak (the handle search steps by 68): DW4's callback and its argument
                           are not after the range */

typedef struct SfxaPrm {
    int mode;
    int lo;
    int hi;
} SfxaPrm;

/* An alpha handle: the parameters of the colour conversion table and the three alpha levels. */
typedef struct SfxaHn {
    volatile int used;  /* 1 while in use (as MwsfdPly's, cri/mwply_ob.h) */
    int changed;              /* the parameters differ from the last colour table built */
    SfxaPrm prm;
} SfxaHn;                     /* 20 bytes in Outbreak: no alpha levels after the parameters */

/* An SFX handle: the stream's component mode, the output layout and size, the tag block, the Z and
 * alpha handles, the conversion tables carved from the work, the picture user data and the field and
 * bottom-up switches. */
typedef struct SfxHn {        /* 144 bytes in Outbreak */
    volatile int used;  /* 1 while in use (as MwsfdPly's, cri/mwply_ob.h) */
    int compo;          /* 4: the component mode of the stream */
    int width;          /* 8: the output buffer size (no output layout, DW4's fxtype, before it) */
    int height;         /* 12 */
    int unitWidth;      /* 16: 1, the width is in pixels; 0, a byte pitch */
    SfxChunk zinf;      /* 20: the tag block */
    int pad32;
    SfxZHn *zhn;        /* 36 */
    int zscale;         /* 40 */
    int zoffset;        /* 44 */
    void *ahn;          /* 48 */
    int colAdj;         /* 52 */
    int tblPtn;         /* 56: the kind of table in tbl[0] (100: given by SFX_SetCnvTable) */
    void *tbl[4];       /* 60: four 1 KB buffers carved from the work (pointers: the converters' loads of them
                           keep their place among the int and char * stores, sfxcnv_CnvAlphFulYcc420mbToArgb8888mb) */
    int pad76[2];
    int work;           /* 84 */
    int wksize;         /* 88 */
    int sud[2];         /* 92: the picture user data and its size */
    int f100;
    int splitField;     /* 104 */
    int progOut;        /* 108 */
    int pad112;
    int cnvBottomUp;    /* 116 */
    char f120[24];
} SfxHn;

/* The conversion-table builders' view of an SFX handle. */
typedef struct SfxCnvTbl SfxCnvTbl;

typedef void (*SfxErrFn)(void *obj, char *msg);

void SFX_Init(void);
void SFX_Finish(void);
void SFX_SetErrFn(SfxErrFn fn, void *obj);
SfxHn *SFX_Create(int work, int wksize, int a2, int a3);
void SFX_Destroy(SfxHn *hn);
void SFXLIB_Error(void *obj, void *info, char *msg);
void SFX_SetCcirFx(int value);
int SFX_GetCcirFx(void);
void SFX_SetForceSplit(int value);
int SFX_GetForceSplit(void);
void SFX_SetCompoMode(SfxHn *hn, int value);
int SFX_GetCompoMode(SfxHn *hn);
void SFX_SetFxType(SfxHn *hn, int value);
int SFX_GetOutBufSize(SfxHn *hn, int *width, int *height);
void SFX_SetCnvTable(SfxHn *hn, int index, int value);
int SFX_GetCnvTable(SfxHn *hn, int index);
void SFX_SetTagInf(SfxHn *hn, char *data, int size);
void SFX_GetTagInf(SfxHn *hn, char **data, int *size);
void SFX_SetOutZscale(SfxHn *hn, int value);
int SFX_GetOutZscale(SfxHn *hn);
void SFX_SetOutZoffset(SfxHn *hn, int value);
int SFX_GetOutZoffset(SfxHn *hn);
void SFX_SetZclip(SfxHn *hn, float zmin, float zmax);
void SFX_GetZclip(SfxHn *hn, float *zmin, float *zmax);
void SFX_GetZfrmRange(SfxHn *hn, SfxFrame *frm, int *first, int *second);
void SFX_SetALumiPrm(SfxHn *hn, int lo, int hi, int mode);
void SFX_GetALumiPrm(SfxHn *hn, int *lo, int *hi, int *mode);
void SFX_SetAlp3Prm(SfxHn *hn, int a, int b, int c);
void SFX_GetAlp3Prm(SfxHn *hn, unsigned char *alpha0, unsigned char *alpha1, unsigned char *alpha2);
void SFX_SetColAdj(SfxHn *hn, int value);
int SFX_GetColAdj(SfxHn *hn);
void SFX_SetSplitField(SfxHn *hn, int value);
int SFX_GetSplitField(SfxHn *hn);
void SFX_SetProgOut(SfxHn *hn, int value);
int SFX_GetProgOut(SfxHn *hn);
void SFX_SetCnvBottomUp(SfxHn *hn, int value);
int SFX_GetCnvBottomUp(SfxHn *hn);
void sfx_ClipFrame(SfxFrame *frm, int second, int first);
void SFX_SetOutBufSize(SfxHn *hn, int width, int height);
void SFX_SetUnitWidth(SfxHn *hn, int value);
void SFX_SetMaxAlpha(SfxHn *hn, int value);
int SFX_GetMaxAlpha(SfxHn *hn);
void SFX_SetPicUsrDat(SfxHn *hn, char *ud, int size);
int SFX_GetSudVersion(SfxHn *hn);
int SFX_GetTypeDivField(SfxHn *hn);
int SFX_GetTypeCcs(SfxHn *hn);
int SFX_GetTypeIntl(SfxHn *hn);
int SFX_GetExtScan(SfxHn *hn);
int SFX_GetExtFlag(SfxHn *hn);
int SFX_GetExtVal0(SfxHn *hn);
int SFX_GetExtVal1(SfxHn *hn);
int SFX_GetExtVal2(SfxHn *hn);
int SFX_GetExtVal3(SfxHn *hn);
void SFX_SetZTblCbFn(SfxHn *hn, SfxZCbFn fn);
void SFX_SetZTblCbArg(SfxHn *hn, int arg);
void SFX_SetOptimizeSpeed(int sw);
void SFX_CnvFrmZ16(SfxHn *hn, SfxFrame *frm, int arg);
void SFX_CnvFrmZ32(SfxHn *hn, SfxFrame *frm, int arg);

int SFX_GetFxType(SfxHn *hn);
void *SFX_SetZbit(void *sfx, int zbit);
void SFX_MakeTable(SfxCnvTbl *tbl, SfxFrame *frm, unsigned int compo);
void SFX_MakeTblZ16(SfxCnvTbl *tbl, SfxFrame *frm);
void SFX_MakeTblZ32(SfxCnvTbl *tbl, SfxFrame *frm);
int SFXINF_GetStmInf(SfxFrame *frm, char *tag);

void SFXA_Init(void);
void SFXA_Finish(void);
SfxaHn *SFXA_Create(void);
void SFXA_MakeAlpLumiTbl(SfxaHn *hn, int unused, CftEntry *table);
void SFXA_MakeAlp3110Tbl(SfxaHn *hn, int unused, CftEntry *table);
void SFXA_MakeAlp3Tbl(SfxaHn *hn, int unused, CftEntry *table);
int SFXA_IsNeedUpdateLumiTbl(SfxaHn *hn);
void SFXA_SetLumiPrm(SfxaHn *hn, int lo, int hi, int mode);
void SFXA_GetLumiPrm(SfxaHn *hn, int *lo, int *hi, int *mode);
void SFXA_SetAlp3Prm(SfxaHn *hn, unsigned char alpha0, unsigned char alpha1, unsigned char alpha2);
void SFXA_GetAlp3Prm(SfxaHn *hn, unsigned char *alpha0, unsigned char *alpha1, unsigned char *alpha2);

void SFXZ_Init(void);
void SFXZ_Finish(void);
SfxZHn *SFXZ_Create(void);
void SFXZ_SetTagInf(SfxZHn *zhn, char *data, int size);
void SFXZ_GetZfrmRange(SfxZHn *zhn, int frame, int *first, int *second);
void SFXZ_SetZclip(SfxZHn *zhn, float zmin, float zmax);
void SFXZ_GetZclip(SfxZHn *zhn, float *zmin, float *zmax);
int SFXZ_IsSetZclip(SfxZHn *zhn);
void SFXZ_MakeCnvZTbl(SfxZHn *zhn, int frame, unsigned int *buf);

#ifdef __cplusplus
}
#endif

#endif

#endif

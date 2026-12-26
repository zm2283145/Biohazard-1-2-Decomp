#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* CRI CFT: the colour-format conversions SFX builds its tables and Z conversions on. */
#ifndef DW4_CRI_CFT_H
#define DW4_CRI_CFT_H

/* One row of a conversion table. */
typedef struct CftEntry {
    short v[4];
} CftEntry;

/* The Z buffer formats of the Z conversions. */
typedef enum CftZFmt {
    CFT_ZFMT_NONE = 0,
    CFT_ZFMT_Z16 = 1,
    CFT_ZFMT_Z24 = 2,
    CFT_ZFMT_Z32 = 3
} CftZFmt;

/* The destination image of a conversion: its format, buffer, stride and size. */
typedef struct CftImage {
    CftZFmt zfmt;
    int *base;
    int stride;
    int lines;          /* the output's line count: the handle's height, or half the frame's */
    int height;
    int width;
} CftImage;

/* An ARGB8888 macroblock source of the Z conversion: the frame's first plane and the bytes of one macroblock line. */
typedef struct CftArgb8888mb {
    int addr;
    int pitch;
    int height;
    int mbPitch;
    int pad16[4];
} CftArgb8888mb;

/* A planar YCC 4:2:0 source of the conversions: the three plane addresses and their pitches. */
typedef struct CftYccPln {
    char *y;
    char *u;
    char *v;
    int ypitch;
    int upitch;
    int vpitch;
    void *rsv;          /* cleared by the caller */
} CftYccPln;

/* The picture an SFX conversion writes: its buffer, size and line stride. */
typedef struct CftOutPic {
    char *addr;       /* 0x00: a char pointer, as the planes are (the converters store it before reading them) */
    int width;        /* 0x04 */
    int height;       /* 0x08 */
    int stride;       /* 0x0C */
    int pad16[2];
    int planeHeight;  /* 0x18: set for the YUV422 output only */
    int pad28;
} CftOutPic;

void CFT_SetFunctionName(char *name);
char *CFT_GetFunctionName(void);
void CFT_SetOptimizeSpeed(int sw);
int CFT_GetOptimizeSpeed(void);
void CFT_Init(void);
void CFT_Finish(void);
void CFT_SetMaxAlpha(int max);
int CFT_GetMaxAlpha(void);
void CFT_InitYcc420mbToArgb8888(void);
void CFT_Ycc420plnToZ16(CftYccPln *src, CftImage *img, int *table);
void CFT_Ycc420plnToZ32(CftYccPln *src, CftImage *img, int *table);
void CFT_Argb8888mbToZ32(unsigned char **src, CftImage *img, int *table);
void CFT_MakeArgb8888ColAdjTbl(void *dst);
void CFT_MakeYcc422ColAdjTbl(void *dst);
void cft_MakeYccTbl(int mode, int lo, int hi, CftEntry *t);
void cft_MakeAlpha3Tbl(CftEntry *t, unsigned char alpha0, unsigned char alpha1, unsigned char alpha2);
void cft_MakeAlpha3TblBlack(CftEntry *t, unsigned char alpha0, unsigned char alpha1, unsigned char alpha2);

#endif

#else
/* CRI CFT: the colour-format conversions SFX builds its tables and Z conversions on. */
#ifndef DW4_CRI_CFT_H
#define DW4_CRI_CFT_H

/* One row of a conversion table. */
typedef struct CftEntry {
    short v[4];
} CftEntry;

/* The Z buffer formats of the Z conversions. */
typedef enum CftZFmt {
    CFT_ZFMT_NONE = 0,
    CFT_ZFMT_Z16 = 1,
    CFT_ZFMT_Z24 = 2,
    CFT_ZFMT_Z32 = 3
} CftZFmt;

/* The destination image of a conversion: its format, buffer, stride and size. */
typedef struct CftImage {
    CftZFmt zfmt;
    int *base;
    int stride;
    int lines;          /* the output's line count: the handle's height, or half the frame's */
    int height;
    int width;
} CftImage;

/* An ARGB8888 macroblock source of the Z conversion: the frame's first plane and the bytes of one macroblock line. */
typedef struct CftArgb8888mb {
    int addr;
    int pitch;
    int height;
    int mbPitch;
    int pad16[4];
} CftArgb8888mb;

/* A planar YCC 4:2:0 source of the conversions: the three plane addresses and their pitches. */
typedef struct CftYccPln {
    char *y;
    char *u;
    char *v;
    int ypitch;
    int upitch;
    int vpitch;
    void *rsv;          /* cleared by the caller */
} CftYccPln;

/* The picture an SFX conversion writes: its buffer, size and line stride. */
typedef struct CftOutPic {
    char *addr;       /* 0x00: a char pointer, as the planes are (the converters store it before reading them) */
    int width;        /* 0x04 */
    int height;       /* 0x08 */
    int stride;       /* 0x0C */
    int pad16[2];
    int planeHeight;  /* 0x18: set for the YUV422 output only */
    int pad28;
} CftOutPic;

void CFT_SetFunctionName(char *name);
char *CFT_GetFunctionName(void);
void CFT_SetOptimizeSpeed(int sw);
int CFT_GetOptimizeSpeed(void);
void CFT_Init(void);
void CFT_Finish(void);
void CFT_SetMaxAlpha(int max);
int CFT_GetMaxAlpha(void);
void CFT_Ycc420rgbToArgb8888(void);
void CFT_Ycc420plnToZ16(CftYccPln *src, CftImage *img, int *table);
void CFT_Ycc420plnToZ32(CftYccPln *src, CftImage *img, int *table);
void CFT_Argb8888mbToZ32(unsigned char **src, CftImage *img, int *table);
void CFT_MakeArgb8888ColAdjTbl(void *dst);
void CFT_MakeYcc422ColAdjTbl(void *dst);
void cft_MakeYccTbl(int mode, int lo, int hi, CftEntry *t);
void cft_MakeAlpha3Tbl(CftEntry *t, unsigned char alpha0, unsigned char alpha1, unsigned char alpha2);
void cft_MakeAlpha3TblBlack(CftEntry *t, unsigned char alpha0, unsigned char alpha1, unsigned char alpha2);

#endif

#endif

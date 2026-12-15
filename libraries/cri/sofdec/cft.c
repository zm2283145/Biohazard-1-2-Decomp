// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > cft.c */
/* CRI CFT: changing the colour format of movie frames. Several conversions are empty in this build.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cft.c. */
#ifdef VERSION_F2   /* File 2's names for these */
#define cft_max_alpha cftlibwork
#endif
#include "cri/cft.h"

typedef struct CftPlane {
    unsigned char *base;
    int height;
    int width;
} CftPlane;

typedef struct CftArgbBuf {
    unsigned char *base;
    int f4;
    int f8;
    int stride;
} CftArgbBuf;

typedef struct CftGifPacket {
    int w[0x600];
} CftGifPacket;

extern int cft_max_alpha;
extern CftGifPacket cftcoladjtbl;
extern char *volatile cft_version_ptr;
int *CFT_GetVersionStr(void);
extern char cft_ver_str[];

/* Sets the version text and full alpha (128). */
// src: DW4 src/cri/cft.c CFT_Init
void CFT_Init(void) {
    cft_version_ptr = cft_ver_str /* "\nCRI CFT/PS2EE Ver.1.33 Build:Jul 29 2003 15:13:52\n" */;
    *CFT_GetVersionStr() = 0;
    CFT_SetMaxAlpha(128);
}

/* Nothing to end. */
// src: DW4 src/cri/cft.c CFT_Finish
void CFT_Finish(void) {
}

/* Where the largest alpha value is kept; DW4's name for it speaks of the version text. */
// src: DW4 src/cri/cft.c CFT_GetVersionStr
int *CFT_GetVersionStr(void) {
    return &cft_max_alpha;
}

/* Sets the largest alpha value. */
// src: DW4 src/cri/cft.c CFT_SetMaxAlpha
void CFT_SetMaxAlpha(int max) {
    *CFT_GetVersionStr() = max;
}

/* The largest alpha value. */
// src: DW4 src/cri/cft.c CFT_GetMaxAlpha
int CFT_GetMaxAlpha(void) {
    return *CFT_GetVersionStr();
}

/* Empty in this build. */
// src: DW4 src/cri/cft.c CFT_Ycc420rgbToArgb8888
void CFT_Ycc420rgbToArgb8888(void) {
}

/* Empty in this build. */
// src: DW4 src/cri/cft.c CFT_Ycc420plnToYcc422pix2
void CFT_Ycc420plnToYcc422pix2(void) {
}

/* Empty in this build. */
// src: DW4 src/cri/cft.c CFT_Ycc420plnToY84C44
void CFT_Ycc420plnToY84C44(void) {
}

/* Empty in this build. */
// src: DW4 src/cri/cft.c CFT_InitYcc420mbToArgb8888
void CFT_InitYcc420mbToArgb8888(void) {
}

/* Empty in this build. */
// src: DW4 src/cri/cft.c CFT_Ycc420plnToA256V
void CFT_Ycc420plnToA256V(void) {
}

/* Empty in this build. */
// src: DW4 src/cri/cft.c CFT_Ycc420plnToZ16
void CFT_Ycc420plnToZ16(CftYccPln *src, CftImage *img, int *table) {
}

/* Empty in this build. */
// src: DW4 src/cri/cft.c CFT_Ycc420plnToZ32
void CFT_Ycc420plnToZ32(CftYccPln *src, CftImage *img, int *table) {
}

/* Empty in this build. */
// src: DW4 src/cri/cft.c CFT_Ycc420mbToZ32
void CFT_Ycc420mbToZ32(void) {
}

#define CFT_ROW(o, s, t)            \
    (o)[0] = (t)[(s)[0]];           \
    (o)[1] = (t)[(s)[4]];           \
    (o)[2] = (t)[(s)[8]];           \
    (o)[3] = (t)[(s)[12]];          \
    (o)[4] = (t)[(s)[16]];          \
    (o)[5] = (t)[(s)[20]];          \
    (o)[6] = (t)[(s)[24]];          \
    (o)[7] = (t)[(s)[28]];          \
    (o)[8] = (t)[(s)[32]];          \
    (o)[9] = (t)[(s)[36]];          \
    (o)[10] = (t)[(s)[40]];         \
    (o)[11] = (t)[(s)[44]];         \
    (o)[12] = (t)[(s)[48]];         \
    (o)[13] = (t)[(s)[52]];         \
    (o)[14] = (t)[(s)[56]];         \
    (o)[15] = (t)[(s)[60]];         \
    (s) += 64;                      \
    (o) += img->stride;

/* Turns the first byte of every pixel of an ARGB8888 macroblock image into a 32-bit Z value through a table. */
// src: DW4 src/cri/cft.c CFT_Argb8888mbToZ32
void CFT_Argb8888mbToZ32(unsigned char **src, CftImage *img, int *table) {
    int rows = img->height / 16;
    int cols = img->width / 16;
    unsigned char *s = *src;
    int *column = img->base;
    int y, x;
    int *o;

    for (y = 0; y < rows; y++) {
        o = column;
        s += cols * 1024;
        for (x = 0; x < cols; x++) {
            CFT_ROW(o, s, table)
            CFT_ROW(o, s, table)
            CFT_ROW(o, s, table)
            CFT_ROW(o, s, table)
            CFT_ROW(o, s, table)
            CFT_ROW(o, s, table)
            CFT_ROW(o, s, table)
            CFT_ROW(o, s, table)
            CFT_ROW(o, s, table)
            CFT_ROW(o, s, table)
            CFT_ROW(o, s, table)
            CFT_ROW(o, s, table)
            CFT_ROW(o, s, table)
            CFT_ROW(o, s, table)
            CFT_ROW(o, s, table)
            CFT_ROW(o, s, table)
        }
        column += 16;
    }
}

/* Empty in this build. */
// src: DW4 src/cri/cft.c CFT_MakeYcc422ColAdjTbl
void CFT_MakeYcc422ColAdjTbl(void *dst) {
}

/* Copies the ready-made colour adjustment table (0x1800 bytes) to dst. */
// src: DW4 src/cri/cft.c CFT_MakeArgb8888ColAdjTbl
void CFT_MakeArgb8888ColAdjTbl(void *dstp) {
    CftGifPacket *dst = dstp;
    *dst = cftcoladjtbl;
}

/* For a frame whose right half is its alpha: puts half the third byte of each right-half pixel, plus 1, into the
   alpha byte of the left-half pixel. */
// src: DW4 src/cri/cft.c cft_MergeArgb8888mbAlpha
void cft_MergeArgb8888mbAlpha(CftPlane *plane) {
    int rows = plane->height / 16;
    int cols = plane->width / 32;
    unsigned char *row = plane->base;
    unsigned char *d, *s;
    int y, x, r, c;

    for (y = 0; y < rows; y++) {
        d = row + 3;
        s = d + cols * 1024 - 1;
        for (x = 0; x < cols; x++) {
            for (r = 0; r < 16; r++) {
                for (c = 0; c < 16; c++) {
                    *d = (*s >> 1) + 1;
                    s += 4;
                    d += 4;
                }
            }
        }
        row += cols * 2048;
    }
}

/* Writes the alpha plane of each 16x16 macroblock through a table into byte 3 of every ARGB8888 pixel of a line
   image. */
// src: DW4 src/cri/cft.c cft_CopyMbAlphaToArgb8888
void cft_CopyMbAlphaToArgb8888(CftPlane *plane, CftArgbBuf *dest, unsigned char *table) {
    int rows = plane->height / 16;
    int cols = plane->width / 32;
    /* match: set before the loop too; without that the row loop is compiled with other registers. */
    unsigned char *s = plane->base + cols * 384;
    int stride = dest->stride;
    unsigned char *d;
    int y, x, r, c;

    for (y = 0; y < rows; y++) {
        s = plane->base + cols * y * 768 + cols * 384;
        for (x = 0; x < cols; x++) {
            d = dest->base + y * 64 + x * stride * 16 + 3;
            for (r = 0; r < 16; r++) {
                for (c = 0; c < 16; c++) {
                    *d = table[*s];
                    s++;
                    d += 4;
                }
                d += stride - 64;
            }
            s += 128;
        }
    }
}

/* The same alpha copy into a macroblock-ordered ARGB8888 buffer (1024 bytes per macroblock). */
// src: DW4 src/cri/cft.c cft_CopyMbAlphaToArgb8888mb
void cft_CopyMbAlphaToArgb8888mb(CftPlane *plane, CftArgbBuf *dest, unsigned char *table) {
    int rows = plane->height / 16;
    int cols = plane->width / 32;
    /* match: both set before the loop too, as above. */
    unsigned char *s = plane->base + cols * 384;
    unsigned char *d = dest->base + 3;
    int y, x, i;

    for (y = 0; y < rows; y++) {
        s = plane->base + cols * y * 768 + cols * 384;
        d = dest->base + cols * y * 1024 + 3;
        for (x = 0; x < cols; x++) {
            for (i = 0; i < 256; i++) {
                *d = table[*s];
                s++;
                d += 4;
            }
            s += 128;
        }
    }
}

extern char cftyuvtbl[];
void CFT_Ycc420mbToArgb8888mbUserTable(void *dst, void *src, void *tbl);
void CFT_Ycc420mbToArgb8888UserTable(void *dst, void *src, void *tbl);

/* Macroblocks to ARGB8888 macroblocks, with the library's own colour table. */
void CFT_Ycc420mbToArgb8888mb(void *dst, void *src) {
    CFT_Ycc420mbToArgb8888mbUserTable(dst, src, cftyuvtbl);
}

/* Macroblocks to an ARGB8888 line image, with the library's own colour table. */
void CFT_Ycc420mbToArgb8888(void *dst, void *src) {
    CFT_Ycc420mbToArgb8888UserTable(dst, src, cftyuvtbl);
}

// cc: mwcps2-3.0.3-020716 -O3 -sdatathreshold 0
/* BOTH GAMES | engine > pictures and textures > bm_picture_header.c */
/* From Marvel vs. Capcom 2's decomp (g-guthrie/mvc2-ps2-decomp, used with the author's permission): src/w1910_d.c.
   It compiles to the same bytes as Outbreak's. */
#include "common.h"

s32 plReport(const char *fmt, ...);

extern char D_00223AF0[]; /* the report when the picture is not "BM" */
extern char D_00223B30[]; /* the report when it is not 24-bit */

char D_00223AF0[64] = "This is not BMP image. @plBMPSetContextFromImage";

char D_00223B30[64] = "Not support except 24bit. @plCreateContextFromBMPImage";

/* Reads a 24-bit BM picture's header s into d: its width, height, row size and colour layout; 0 (with a report) when
   it is not "BM" or not 24-bit.
   Both games. */
// src: MVC2 src/w1910_d.c func_003F3770
s32 read_bmp_header(s32 *d, u16 *s) {
    s32 w;
    if (s[0] != 0x4D42) {
        plReport(D_00223AF0);
        return 0;
    }
    d[1] = s[9] | (s[10] << 16);
    d[2] = s[11] | (s[12] << 16);
    if (s[14] != 0x18) {
        plReport(D_00223B30);
        return 0;
    }
    d[5] = 3;
    w = d[1];
    d[3] = w * 3;
    d[6] = 8;
    d[7] = 0x10;
    d[8] = 0xFF;
    d[9] = 8;
    d[10] = 8;
    d[11] = 0xFF;
    d[12] = 8;
    d[13] = 0;
    d[14] = 0xFF;
    d[15] = 0;
    d[16] = 0;
    d[17] = 0;
    d[0] = 0;
    return 1;
}

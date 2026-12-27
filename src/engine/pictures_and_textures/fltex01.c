/* BOTH GAMES | engine > pictures and textures > fltex01.c */
/* Capcom's flPS2 textures: filling a texture's entry from a texture context.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/fl/fltex01.c. */
#include "fltex.h"

/* A texture as it is handed in. */
typedef struct TEXCTX {
    int x0;             /* 0x00 */
    int w;              /* 0x04 */
    int h;              /* 0x08 */
    int x0C;            /* 0x0C */
    int cache;          /* 0x10 */
    int fmt;            /* 0x14: 0 4-bit, 1 8-bit, 2 16-bit, 3 24-bit, 4 32-bit */
} TEXCTX;

/* MH1's names for the two messages "Not supported width...%d" and "Not supported height...%d". */
extern char lit_401_0035BEB0[], lit_402_0035BEF0[];

int flPS2GetTextureBuffWidth();

int flPS2GetTextureVramBlock(FlTexture *t);

int flPS2GetTextureSize(int pix, int w, int h, int mips);

void flLogOut();

char lit_401_0035BEB0[64] = "Not supported width...%d @flPS2GetTextureInfoFromContext";

char lit_402_0035BEF0[64] = "Not supported height...%d @flPS2GetTextureInfoFromContext";

/* Fills a texture's entry from context c and works out its GS sizes; 0 when the width or height is not a power of two
   from 32 to 1024.
   Both games. */
// src: MH1 0x00187DF0
int flPS2GetTextureInfoFromContext(TEXCTX *c, int mips, int handle, int owner) {
    FlTexture *t = &flTexture[(handle & 0xFFFF) - 1];
    int n;

    t->used = 1;
    t->owner = owner;
    t->flags = c->x0;
    t->w = c->w;
    t->h = c->h;
    t->swizzled = 0;
    t->mem = 0;
    t->unk2C = 0;
    t->unk37 = 0;
    t->mips = mips;
    switch (c->fmt) {
    case 0:
        t->psm = PSMT4;
        t->bpp = 0;
        break;
    case 1:
        t->psm = PSMT8;
        t->bpp = 1;
        break;
    case 2:
        t->psm = PSMCT16;
        t->bpp = 2;
        break;
    case 3:
        t->psm = PSMCT24;
        t->bpp = 3;
        break;
    case 4:
        t->psm = PSMCT32;
        t->bpp = 4;
        break;
    }
    n = c->w;
    switch (n) {
    case 0x400:
    case 0x200:
    case 0x100:
    case 0x80:
    case 0x40:
    case 0x20:
        break;
    default:
        flLogOut(lit_401_0035BEB0, n);
        return 0;
    }
    t->tw = flPS2GetTextureBuffWidth(t->w, n);
    n = c->h;
    switch (n) {
    case 0x400:
    case 0x200:
    case 0x100:
    case 0x80:
    case 0x40:
    case 0x20:
        break;
    default:
        flLogOut(lit_402_0035BEF0, n);
        return 0;
    }
    t->th = flPS2GetTextureBuffWidth(t->h, n);
    t->blocks = flPS2GetTextureVramBlock(t);
    t->align = 0x20;
    t->size = flPS2GetTextureSize(t->psm, t->w, t->h, t->mips);
    return 1;
}

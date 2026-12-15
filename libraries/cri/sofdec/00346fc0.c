// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > 00346fc0.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/00346fc0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

typedef signed char Sint8;
typedef signed int  Sint32;

typedef struct {
    Sint8  pad0[80];
    Sint32 f80;
    Sint32 f84;
    Sint32 f88;
    Sint32 f92;
} INF;

typedef struct {
    Sint8  pad0[168];
    void  *f168;
} SFX;

extern void SFX_GetTagInf(void *p, Sint32 *a, Sint32 *b);


// src: GODHAND src/cod/00346fc0.c mwsfsfx_SetSfxInfTag
void mwsfsfx_SetSfxInfTag(SFX *sfx, Sint32 unused, INF *inf) {
    Sint32 a;
    Sint32 b;

    SFX_GetTagInf(sfx->f168, &a, &b);
    inf->f80 = a;
    inf->f84 = b;
    inf->f88 = 0;
    inf->f92 = 0;
}

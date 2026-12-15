// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfx_0_SFX_SetErrFn.c */
/* CRI SFX: the error function.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

typedef struct SfxCbSlot {
    SfxErrFn fn;
    void *obj;
    int count;
} SfxCbSlot;

typedef struct SfxLib {
    int nhn;
    int maxhn;
    SfxCbSlot err;
    int ccirFx;
    SfxHn hn[8];
    int pad984[4];
} SfxLib;

extern SfxLib sfx_libwork;

/* Sets the function that errors are reported to. */
// src: DW4 src/cri/sfx.c SFX_SetErrFn
void SFX_SetErrFn(SfxErrFn fn, void *obj) {
    SfxCbSlot *err = &sfx_libwork.err;
    err->fn = fn;
    err->obj = obj;
}

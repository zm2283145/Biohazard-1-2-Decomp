// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfx_0_SFXLIB_Error.c */
/* CRI SFX: reporting an error.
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

/* Counts an error and passes its message to the error function, if one is set. */
// src: DW4 src/cri/sfx.c SFXLIB_Error
void SFXLIB_Error(void *obj, void *info, char *msg) {
    SfxCbSlot *slot = &sfx_libwork.err;
    SfxErrFn fn = slot->fn;
    void *cbobj = slot->obj;
    slot->count++;
    if (fn != 0) {
        fn(cbobj, msg);
    }
}

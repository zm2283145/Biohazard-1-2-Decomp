// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfxa_scan.c */
/* CRI SFX, alpha part (SFXA): its work and a handle's start values.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxa.c. */
#include "cri/sfx_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"

typedef struct SfxaLib {
    int nhn;
    int maxhn;
    SfxaHn hn[8];
} SfxaLib;

extern SfxaLib sfxa_lib;

/* Clears the alpha part's work, with room for 8 handles. */
// src: DW4 src/cri/sfxa.c sfxalp_InitLibWork
void sfxalp_InitLibWork(void) {
    memset(&sfxa_lib, 0, sizeof(SfxaLib));
    sfxa_lib.maxhn = 8;
}

/* The first free alpha handle, or 0. */
/* match: the in-use word is read through a volatile pointer; the game leaves the delay slot of the loop branch
   empty. */
// src: DW4 src/cri/sfxa.c sfxalp_SearchFreeHn
SfxaHn *sfxalp_SearchFreeHn(void) {
    int maxhn = sfxa_lib.maxhn;
    SfxaHn *tbl = sfxa_lib.hn;
    volatile SfxaHn *hn;
    int i;

    for (i = 0; i < maxhn; i++) {
        hn = &tbl[i];
        if (hn->used == 0) {
            return (SfxaHn *)hn;
        }
    }
    return 0;
}

/* Sets an alpha handle to mode 0 with brightness 31 and 100 as the limits, its table still to be made. */
void sfxalp_InitHn(SfxaHn *hn) {
    SfxaPrm *prm = &hn->prm;

    prm->mode = 0;
    prm->lo = 31;
    prm->hi = 100;
    hn->changed = 1;
}

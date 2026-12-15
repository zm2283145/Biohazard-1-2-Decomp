// cc: ee-gcc2.96 -O2
/* FILE 2 ONLY | libraries > cri > sofdec > func_001611D8_f2.c */
/* CRI Sofdec effects: the composition mode.
   From a matched decomp.me scratch (decomp.me/scratch/WNSmi). */
#define mwPlyFxGetCompoMode func_001611D8

typedef int Sint32;
typedef Sint32 Bool;
typedef struct MW_PLY_OBJ *MWPLY;
typedef struct SFX_OBJ *SFX;

extern char D_00228570[];

Bool MWSFD_IsEnableHndl(MWPLY mwply);
void MWSFSVM_Error(const char *msg);
SFX MWSFSFX_GetSfxHn(MWPLY mwply);
Sint32 SFX_GetCompoMode(SFX sfx);

/* The composition mode of the movie's frames. 0, after an error report, when the player handle is not valid. */
// src: DECOMPME WNSmi.c mwPlyFxGetOutZoffset
Sint32 mwPlyFxGetCompoMode(MWPLY mwply) {
    SFX sfx;

    if (!MWSFD_IsEnableHndl(mwply)) {
        MWSFSVM_Error(D_00228570 /* "E2011915: mwPlyFxGetCompoMode: handle is invalid." */);
        return 0;
    }

    sfx = MWSFSFX_GetSfxHn(mwply);
    return SFX_GetCompoMode(sfx);
}

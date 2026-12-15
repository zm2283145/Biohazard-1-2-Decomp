// cc: ee-gcc2.96 -O2
/* FILE 2 ONLY | libraries > cri > sofdec > func_00162170_f2.c */
/* CRI Sofdec effects: the largest alpha value.
   From a matched decomp.me scratch (decomp.me/scratch/WNSmi). */
#define MWSFD_GetMaxAlpha func_00162170

typedef int Sint32;
typedef Sint32 Bool;
typedef struct MW_PLY_OBJ *MWPLY;
typedef struct SFX_OBJ *SFX;

extern char D_00228958[];

Bool MWSFD_IsEnableHndl(MWPLY mwply);
void MWSFSVM_Error(const char *msg);
SFX MWSFSFX_GetSfxHn(MWPLY mwply);
Sint32 SFX_GetMaxAlpha(SFX sfx);

/* The largest alpha value a movie's frames get. 0, after an error report, when the player handle is not valid. */
// src: DECOMPME WNSmi.c mwPlyFxGetOutZoffset
Sint32 MWSFD_GetMaxAlpha(MWPLY mwply) {
    SFX sfx;

    if (!MWSFD_IsEnableHndl(mwply)) {
        MWSFSVM_Error(D_00228958 /* "E304161: MWSFD_GetMaxAlpha: handle is invalid." */);
        return 0;
    }

    sfx = MWSFSFX_GetSfxHn(mwply);
    return SFX_GetMaxAlpha(sfx);
}

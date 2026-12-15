// cc: ee-gcc2.96 -O2
/* FILE 2 ONLY | libraries > cri > sofdec > func_00161448_f2.c */
/* CRI Sofdec effects: the scale of the Z values it writes.
   From a matched decomp.me scratch (decomp.me/scratch/WNSmi). */
#define mwPlyFxGetOutZscale func_00161448

typedef int Sint32;
typedef Sint32 Bool;
typedef struct MW_PLY_OBJ *MWPLY;
typedef struct SFX_OBJ *SFX;

extern char D_00228658[];

Bool MWSFD_IsEnableHndl(MWPLY mwply);
void MWSFSVM_Error(const char *msg);
SFX MWSFSFX_GetSfxHn(MWPLY mwply);
Sint32 SFX_GetOutZscale(SFX sfx);

/* The scale of a movie's output Z values. 0, after an error report, when the player handle is not valid. */
// src: DECOMPME WNSmi.c mwPlyFxGetOutZoffset
Sint32 mwPlyFxGetOutZscale(MWPLY mwply) {
    SFX sfx;

    if (!MWSFD_IsEnableHndl(mwply)) {
        MWSFSVM_Error(D_00228658 /* "E2011919: mwPlyFxGetOutZscale: handle is invalid." */);
        return 0;
    }

    sfx = MWSFSFX_GetSfxHn(mwply);
    return SFX_GetOutZscale(sfx);
}

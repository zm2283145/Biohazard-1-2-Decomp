// cc: ee-gcc2.96 -O2
/* FILE 2 ONLY | libraries > cri > sofdec > func_00161510_f2.c */
/* CRI Sofdec effects: the offset of the Z values it writes.
   From a matched decomp.me scratch (decomp.me/scratch/WNSmi). */
#define mwPlyFxGetOutZoffset func_00161510

typedef int Sint32;
typedef Sint32 Bool;
typedef struct MW_PLY_OBJ *MWPLY;
typedef struct SFX_OBJ *SFX;

extern char D_002286C8[];

Bool MWSFD_IsEnableHndl(MWPLY mwply);
void MWSFSVM_Error(const char *msg);
SFX MWSFSFX_GetSfxHn(MWPLY mwply);
Sint32 SFX_GetOutZoffset(SFX sfx);

/* The offset of a movie's output Z values. 0, after an error report, when the player handle is not valid. */
// src: DECOMPME WNSmi.c mwPlyFxGetOutZoffset
Sint32 mwPlyFxGetOutZoffset(MWPLY mwply) {
    SFX sfx;

    if (!MWSFD_IsEnableHndl(mwply)) {
        MWSFSVM_Error(D_002286C8 /* "E2011921: mwPlyFxGetOutZoffset: handle is invalid." */);
        return 0;
    }

    sfx = MWSFSFX_GetSfxHn(mwply);
    return SFX_GetOutZoffset(sfx);
}

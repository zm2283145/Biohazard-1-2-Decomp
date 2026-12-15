// cc: ee-gcc2.96 -O2
/* FILE 2 ONLY | libraries > cri > sofdec > func_001613E0_f2.c */
/* CRI Sofdec effects: the scale of the Z values it writes.
   From a matched decomp.me scratch (decomp.me/scratch/8x5mt). */
#define mwPlyFxSetOutZscale func_001613E0

typedef int Sint32;
typedef Sint32 Bool;
typedef struct MW_PLY_OBJ *MWPLY;
typedef struct SFX_OBJ *SFX;

extern char f2_D_00228620[];

Bool MWSFD_IsEnableHndl(MWPLY mwply);
void MWSFSVM_Error(const char *msg);
SFX MWSFSFX_GetSfxHn(MWPLY mwply);
void SFX_SetOutZscale(SFX sfx, Sint32 z_scale);

/* Sets the scale of a movie's output Z values. Reports an error when the player handle is not valid. */
// src: DECOMPME 8x5mt.c mwPlyFxSetOutZoffset
void mwPlyFxSetOutZscale(MWPLY mwply, Sint32 z_scale) {
    SFX sfx;

    if (!MWSFD_IsEnableHndl(mwply)) {
        MWSFSVM_Error(f2_D_00228620 /* "E2011918: mwPlyFxSetOutZscale: handle is invalid." */);
        return;
    }

    sfx = MWSFSFX_GetSfxHn(mwply);
    SFX_SetOutZscale(sfx, z_scale);
}

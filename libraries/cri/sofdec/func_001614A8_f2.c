// cc: ee-gcc2.96 -O2
/* FILE 2 ONLY | libraries > cri > sofdec > func_001614A8_f2.c */
/* CRI Sofdec effects: the offset of the Z values it writes.
   From a matched decomp.me scratch (decomp.me/scratch/8x5mt). */
#define mwPlyFxSetOutZoffset func_001614A8

typedef int Sint32;
typedef Sint32 Bool;
typedef struct MW_PLY_OBJ *MWPLY;
typedef struct SFX_OBJ *SFX;

extern char D_00228690[];

Bool MWSFD_IsEnableHndl(MWPLY mwply);
void MWSFSVM_Error(const char *msg);
SFX MWSFSFX_GetSfxHn(MWPLY mwply);
void SFX_SetOutZoffset(SFX sfx, Sint32 z_offset);

/* Sets the offset of a movie's output Z values. Reports an error when the player handle is not valid. */
// src: DECOMPME 8x5mt.c mwPlyFxSetOutZoffset
void mwPlyFxSetOutZoffset(MWPLY mwply, Sint32 z_offset) {
    SFX sfx;

    if (!MWSFD_IsEnableHndl(mwply)) {
        MWSFSVM_Error(D_00228690 /* "E2011920: mwPlyFxSetOutZoffset: handle is invalid." */);
        return;
    }

    sfx = MWSFSFX_GetSfxHn(mwply);
    SFX_SetOutZoffset(sfx, z_offset);
}

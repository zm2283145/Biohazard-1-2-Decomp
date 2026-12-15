// cc: ee-gcc2.96 -O2
/* FILE 2 ONLY | libraries > cri > sofdec > func_00162108_f2.c */
/* CRI Sofdec effects: the largest alpha value.
   From a matched decomp.me scratch (decomp.me/scratch/8x5mt). */
#define MWSFD_SetMaxAlpha func_00162108

typedef int Sint32;
typedef Sint32 Bool;
typedef struct MW_PLY_OBJ *MWPLY;
typedef struct SFX_OBJ *SFX;

extern char D_00228928[];

Bool MWSFD_IsEnableHndl(MWPLY mwply);
void MWSFSVM_Error(const char *msg);
SFX MWSFSFX_GetSfxHn(MWPLY mwply);
void SFX_SetMaxAlpha(SFX sfx, Sint32 max_alpha);

/* Sets the largest alpha value a movie's frames get. Reports an error when the player handle is not valid. */
// src: DECOMPME 8x5mt.c mwPlyFxSetOutZoffset
void MWSFD_SetMaxAlpha(MWPLY mwply, Sint32 max_alpha) {
    SFX sfx;

    if (!MWSFD_IsEnableHndl(mwply)) {
        /* @bug: the report names MWSFD_GetMaxAlpha, not this function. */
        MWSFSVM_Error(D_00228928 /* "E304162: MWSFD_GetMaxAlpha: handle is invalid." */);
        return;
    }

    sfx = MWSFSFX_GetSfxHn(mwply);
    SFX_SetMaxAlpha(sfx, max_alpha);
}

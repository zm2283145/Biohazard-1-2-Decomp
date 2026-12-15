// cc: ee-gcc2.96 -O2 -G0 -g3
/* FILE 2 ONLY | libraries > cri > sofdec > func_001601B8_f2.c */
/* CRI Sofdec player: the sound volume.
   From a matched decomp.me scratch (decomp.me/scratch/QxXsS). */
#define MWSFRNA_GetOutVol func_0015F468
#define mwSfdGetOutVol func_001601B8

typedef int Sint32;
typedef Sint32 Bool;
typedef struct MW_PLY_OBJ *MWPLY;

extern char D_00227F68[];

Bool MWSFD_IsEnableHndl(MWPLY mwply);
void MWSFSVM_Error(const char *msg);
Sint32 MWSFRNA_GetOutVol(MWPLY mwply);

/* The volume of the movie's sound. 0, after an error report, when the player handle is not valid. */
// src: DECOMPME QxXsS.c mwPlyGetAdxtHn
Sint32 mwSfdGetOutVol(MWPLY mwply) {
    if (!MWSFD_IsEnableHndl(mwply)) {
        MWSFSVM_Error(D_00227F68 /* "E1122606 mwSfdGetOutVol: handle is invalid." */);
        return 0;
    }

    return MWSFRNA_GetOutVol(mwply);
}

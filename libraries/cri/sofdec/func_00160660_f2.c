// cc: ee-gcc2.96 -O2
/* FILE 2 ONLY | libraries > cri > sofdec > func_00160660_f2.c */
/* CRI Sofdec player: the playback speed.
   From a matched decomp.me scratch (decomp.me/scratch/8x5mt). */
#define mwPlySetSpeed func_00160660

typedef int Sint32;
typedef Sint32 Bool;
typedef struct MW_PLY_OBJ *MWPLY;

extern char D_002280C8[];

Bool MWSFD_IsEnableHndl(MWPLY mwply);
void MWSFSVM_Error(const char *msg);
void *mwPlyGetSfdHn(MWPLY mwply);
void SFD_SetSpeed(void *sfd, Sint32 speed);

/* Sets how fast the movie plays. Reports an error when the player handle is not valid. */
// src: DECOMPME 8x5mt.c mwPlyFxSetOutZoffset
void mwPlySetSpeed(MWPLY mwply, Sint32 speed) {
    void *sfd;

    if (!MWSFD_IsEnableHndl(mwply)) {
        MWSFSVM_Error(D_002280C8 /* "E302251: mwPlySetSpeed: handle is invalid." */);
        return;
    }

    sfd = mwPlyGetSfdHn(mwply);
    SFD_SetSpeed(sfd, speed);
}

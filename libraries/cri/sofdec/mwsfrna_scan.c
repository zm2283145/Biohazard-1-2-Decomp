// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwsfrna_scan.c */
/* CRI Sofdec player: the sound's pan, and sharing the scratchpad with the game.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfrna.c. */
#ifndef VERSION_F2   /* File 1's name for it */
#define SFD_GetOutPan func_00165F28
#endif
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

int mwrsc_owner = 0;

/* The pan of one sound channel. */
// src: DW4 src/cri/mwsfrna.c MWSFRNA_GetOutPan
int MWSFRNA_GetOutPan(MwsfdPly *ply, int ch) {
    return SFD_GetOutPan(ply->sfd, ch);
}

extern int mwrsc_owner;
extern char mwrsc_sfdrsc[];
extern char mwrsc_usrrsc[];
void mwrsc_WaitSprDmaEnd(void);
void MWSPR_SaveSprMem(int spr, int size, void *dst);
void MWSPR_RestoreSprMem(void *src, int size, int spr);
void MWDMA_WaitEnd(int ch);

/* Gives the scratchpad back to the game: keeps the movie's 16 KiB and loads the game's. */
void MWRSC_RestoreRsc(void) {
    if (mwrsc_owner != 0) {
        mwrsc_WaitSprDmaEnd();
        MWSPR_SaveSprMem(0, 0x4000, mwrsc_sfdrsc);
        MWDMA_WaitEnd(8);
        MWSPR_RestoreSprMem(mwrsc_usrrsc, 0x4000, 0);
        MWDMA_WaitEnd(9);
        mwrsc_owner = 0;
    }
}

/* Gives the scratchpad to the movie: keeps the game's 16 KiB and loads the movie's. */
void MWRSC_SaveRsc(void) {
    if (mwrsc_owner != 1) {
        mwrsc_WaitSprDmaEnd();
        MWSPR_SaveSprMem(0, 0x4000, mwrsc_usrrsc);
        MWDMA_WaitEnd(8);
        MWSPR_RestoreSprMem(mwrsc_sfdrsc, 0x4000, 0);
        MWDMA_WaitEnd(9);
        mwrsc_owner = 1;
    }
}

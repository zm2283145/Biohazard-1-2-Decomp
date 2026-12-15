// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfcre_0_mwsfcre_AllFree.c */
/* CRI Sofdec player, creation: giving all memory back.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfcre.c. */
#include "cri/mwply_ob.h" /* Outbreak's layout of the player handle */

#define MWSFD_MALLOC_MAX 32

void MWSFD_Free(MwsfdPly *ply, void *ptr);

/* Gives back every block the player has taken, the last one first. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_AllFree
void mwsfcre_AllFree(MwsfdPly *ply) {
    void **blk = &ply->mallocBlk[MWSFD_MALLOC_MAX - 1];
    int i;

    for (i = MWSFD_MALLOC_MAX - 1; i >= 0; i--) {
        if (*blk != 0) {
            MWSFD_Free(ply, *blk);
            *blk = 0;
        }
        blk--;
    }
}

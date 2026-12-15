// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfcre_0_mwsfcre_OrgMalloc.c */
/* CRI Sofdec player, creation: taking memory from the player's work area.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfcre.c. */
#include "cri/mwply_ob.h" /* Outbreak's layout of the player handle */

/* Takes the next size bytes of the player's work area; 0 when they do not fit. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_OrgMalloc
void *mwsfcre_OrgMalloc(MwsfdPly *ply, int size) {
    MwsfdMemPool *pool = &ply->pool;
    unsigned int used = pool->used + size;
    char *block = 0;

    if ((unsigned int)pool->size >= used) {
        block = pool->cur;
        pool->used = used;
        pool->cur = block + size;
    }
    return block;
}

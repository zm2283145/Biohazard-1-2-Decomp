// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwsfcre_0_MWSFD_Malloc.c */
/* CRI Sofdec player, creation: taking memory.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfcre.c. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

#define MWSFD_MALLOC_MAX 32

void *mwsfcre_OrgMalloc(MwsfdPly *ply, int size);
void *mwsfcre_UsrMalloc(int size);
int mwsfcre_IncMallocCnt(MwsfdPly *ply);

char E2053001_MWSFD_Malloc_cnt_over[40] = "E2053001 MWSFD_Malloc: cnt over.";

/* Takes a block from the player's work area if it has one, otherwise through the user's malloc function, and notes
   it for mwsfcre_AllFree; 0 on an error. */
// src: DW4 src/cri/mwsfcre.c MWSFD_Malloc
void *MWSFD_Malloc(MwsfdPly *ply, int size) {
    void *block;

    if (ply->mallocCnt >= MWSFD_MALLOC_MAX) {
        MWSFSVM_Error(E2053001_MWSFD_Malloc_cnt_over);
        return 0;
    }
    if (size < 0) {
        return 0;
    }
    if (ply->pool.base != 0) {
        block = mwsfcre_OrgMalloc(ply, size);
    } else {
        block = mwsfcre_UsrMalloc(size);
    }
    if (block != 0) {
        ply->mallocBlk[ply->mallocCnt] = block;
        mwsfcre_IncMallocCnt(ply);
    }
    return block;
}

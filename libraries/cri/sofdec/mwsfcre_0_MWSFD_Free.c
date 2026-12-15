// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfcre_0_MWSFD_Free.c */
/* CRI Sofdec player, creation: giving memory back, and a new player's conditions.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfcre.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mwply_ob.h" /* Outbreak's layout of the player handle */

int mwsfcre_DecMallocCnt(MwsfdPly *ply);
void mwsfcre_OrgFree(MwsfdPly *ply, void *ptr);
void mwsfcre_UsrFree(void *ptr);

/* Gives a block back to the player's work area or to the user's free function, and counts it out. */
// src: DW4 src/cri/mwsfcre.c MWSFD_Free
void MWSFD_Free(MwsfdPly *ply, void *ptr) {
    if (ply->pool.base != 0) {
        mwsfcre_OrgFree(ply, ptr);
    } else {
        mwsfcre_UsrFree(ptr);
    }
    mwsfcre_DecMallocCnt(ply);
}

/* Sets a new player's stream conditions: the sync mode and, from the display cycle and latency, the three
   vertical-sync times in microseconds. */
// src: DW4 src/cri/mwsfcre.c MWSFCRE_SetCondSfd
void MWSFCRE_SetCondSfd(MwsfdPly *ply, MwsfdCreInf *cprm, int dispCycle, int dispLatency) {
    void *sfd = ply->sfd;
    double exact;
    int nearest;

    SFD_SetCond(sfd, 8, 0);
    SFD_SetCond(sfd, 1, 1);
    SFD_SetCond(sfd, 0, 0);
    SFD_SetCond(sfd, 23, 4);
    exact = dispCycle * dispLatency * 1000 + 0.5;
    nearest = (int)exact;
    nearest = (nearest > exact) ? nearest - 1 : nearest;
    SFD_SetCond(sfd, 45, nearest);
    SFD_SetCond(sfd, 44, nearest);
    SFD_SetCond(sfd, 42, nearest);
    SFD_SetCond(sfd, 15, 2);
    SFD_SetCond(sfd, 51, 0);
    SFD_SetCond(sfd, 14, 0);
    SFD_SetCond(sfd, 28, 0);
    SFD_SetMpvCond(sfd, 5, 0);
}

// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwsfcre_scan2.c */
/* CRI Sofdec player, creation: ending a player.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfcre.c. */
#define mwply_vtbl mwsfd_if
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"
#include "cri/lsc.h"

extern MwsfdPlyVtbl mwply_vtbl;
int mwsfcre_GetMallocCnt(MwsfdPly *ply);
void mwsfcre_AllFree(MwsfdPly *ply);
void MWSFCRE_DestroySfd(void *sfd);

char E2053005_forgot_free[24] = "E2053005: forgot free.";

/* Stops a player, gives back everything it holds and frees its handle. */
// src: DW4 src/cri/mwsfcre.c mwSfdDestroy
void mwSfdDestroy(MwsfdPly *ply) {
    if (ply != 0) {
        mwSfdStopDec(ply);
        ply->used = 0;
        MWSFTAG_DestroyAinfSj(ply);
        if (ply->sfx != 0) {
            MWSFSFX_Destroy(ply->sfx);
        }
        if (ply->lsc != 0) {
            LSC_Destroy(ply->lsc);
        }
        if (ply->stm != 0) {
            MWSTM_Destroy(ply->stm);
        }
        if (ply->defSj != 0) {
            ply->defSj->vtbl->destroy(ply->defSj);
        }
        if (ply->memSj != 0) {
            ply->memSj->vtbl->destroy(ply->memSj);
        }
        if (ply->sfd != 0) {
            MWSFCRE_DestroySfd(ply->sfd);
        }
        MWSST_Destroy(&ply->sst);
        mwsfcre_AllFree(ply);
        if (mwsfcre_GetMallocCnt(ply) != 0) {
            MWSFSVM_Error(E2053005_forgot_free);
        }
        memset(ply, 0, sizeof(MwsfdPly));
        ply->used = 0;
        ply->vtbl = &mwply_vtbl;
    }
}

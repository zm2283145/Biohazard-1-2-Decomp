// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwply_GetStmStatRead.c */
/* CRI Sofdec player: whether a read is running.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c. */
#include "cri/lsc.h"
#include "cri/cri_mwsfd.h"

/* Whether the player's file stream is reading, or else the stream of its list of files; 0 without a handle or a
   stream. */
// src: DW4 src/cri/mwplyprm.c mwply_GetStmStatRead
int mwply_GetStmStatRead(MwsfdPly *ply) {
    void *stm;
    struct LscObj *lsc;

    if (ply == 0) {
        return 0;
    }
    stm = ply->stm;
    lsc = ply->lsc;
    if (stm == 0) {
        if (lsc == 0) {
            return 0;
        }
        return lsc->stm ? MWSTM_GetStatRead(lsc->stm) : 0;
    }
    return MWSTM_GetStatRead(stm);
}

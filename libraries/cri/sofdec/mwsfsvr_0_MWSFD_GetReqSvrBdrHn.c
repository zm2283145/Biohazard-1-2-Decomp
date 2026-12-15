// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_MWSFD_GetReqSvrBdrHn.c */
/* CRI Sofdec server: the words of a player that keep the server out of it and show it inside.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c. */
#include "cri/mwply_ob.h" /* Outbreak's layout */

/* Whether the server is in the player's step. */
// src: DW4 src/cri/mwsfsvr.c MWSFD_GetReqSvrBdrHn
int MWSFSVR_GetHnMwplySvrFlg(MwsfdPly *ply) {
    return ply->svrBusy;
}

/* Marks whether the server is in the player's step. */
void MWSFSVR_SetHnMwplySvrFlg(MwsfdPly *ply, int sw) {
    ply->svrBusy = sw;
}

/* Whether the server is asked to stay out of the player. */
int MWSFD_GetReqSvrBdrHn(MwsfdPly *ply) {
    return ply->waitingSvr;
}

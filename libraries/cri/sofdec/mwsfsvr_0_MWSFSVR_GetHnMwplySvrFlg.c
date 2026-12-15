// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_MWSFSVR_GetHnMwplySvrFlg.c */
/* CRI Sofdec server: the word that shows it in a player's Sofdec step.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c. */
#include "cri/mwply_ob.h" /* Outbreak's layout */

/* Whether the server is in the player's Sofdec step; the same code as MWSFSVR_GetHnMwplySvrFlg for the next word. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVR_GetHnMwplySvrFlg
int MWSFSVR_GetHnSfdSvrFlg(MwsfdPly *ply) {
    return ply->inSfdExec;
}

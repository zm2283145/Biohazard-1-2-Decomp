// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_MWSFD_GetReqSvrBdrLib.c */
/* CRI Sofdec server: the word that keeps it out of any player.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

/* Whether the server is asked to stay out of any player. */
// src: DW4 src/cri/mwsfsvr.c MWSFD_GetReqSvrBdrLib
int MWSFD_GetReqSvrBdrLib(void) {
    return MWSFLIB_GetLibWorkPtr()->waitingSvr;
}

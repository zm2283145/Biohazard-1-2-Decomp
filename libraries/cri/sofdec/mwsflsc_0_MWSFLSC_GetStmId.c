// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsflsc_0_MWSFLSC_GetStmId.c */
/* CRI Sofdec player: a number from its list of files.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsflsc.c. */
#include "cri/lsc.h"
#include "cri/cri_mwsfd.h"

/* The number (id) of the list's file at place no. */
// src: DW4 src/cri/mwsflsc.c MWSFLSC_GetStmId
int MWSFLSC_GetStmId(MwsfdPly *ply, int no) {
    return LSC_GetStmId(ply->lsc, no);
}

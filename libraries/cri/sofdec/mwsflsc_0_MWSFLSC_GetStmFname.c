// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsflsc_0_MWSFLSC_GetStmFname.c */
/* CRI Sofdec player: a name from its list of files.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsflsc.c. */
#include "cri/lsc.h"
#include "cri/cri_mwsfd.h"

/* The name of the list's file with the number id. */
// src: DW4 src/cri/mwsflsc.c MWSFLSC_GetStmFname
char *MWSFLSC_GetStmFname(MwsfdPly *ply, int id) {
    return LSC_GetStmFname(ply->lsc, id);
}

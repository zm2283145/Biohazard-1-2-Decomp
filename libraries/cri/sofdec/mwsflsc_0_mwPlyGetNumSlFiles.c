// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsflsc_0_mwPlyGetNumSlFiles.c */
/* CRI Sofdec player: how many files its list holds.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsflsc.c. */
#include "cri/lsc.h"
#include "cri/cri_mwsfd.h"

/* How many files the player's list holds. */
// src: DW4 src/cri/mwsflsc.c mwPlyGetNumSlFiles
int mwPlyGetNumSlFiles(MwsfdPly *ply) {
    return LSC_GetNumStm(ply->lsc);
}

// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsflsc_0_MWSFLSC_IsFsStatErr.c */
/* CRI Sofdec player: whether its list of files has failed.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsflsc.c. */
#include "cri/lsc.h"

/* 1 when the list is in its error state. */
// src: DW4 src/cri/mwsflsc.c MWSFLSC_IsFsStatErr
int MWSFLSC_IsFsStatErr(LscObj *lsc) {
    return LSC_GetStat(lsc) == LSC_STAT_ERROR;
}

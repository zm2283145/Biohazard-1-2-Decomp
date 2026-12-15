// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mps_1.c */
/* CRI stream splitter (MPS): clearing a packet header record.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mps.c. */
#include "cri/mps.h"

/* Marks the fields of a packet header record as not read yet (-1). Written with the system header's type; DW4's
   mpslib_InitSys has the same code. */
// src: DW4 src/cri/mps.c mpslib_InitSys
void mpslib_InitPket(MpsSysHd *sysHd) {
    sysHd->headerLength = -1;
    sysHd->rateBound = -1;
    sysHd->audioBound = -1;
    sysHd->videoBound = -1;
    sysHd->fixedFlag = -1;
    sysHd->cspsFlag = -1;
    sysHd->audioLockFlag = -1;
    sysHd->videoLockFlag = -1;
}

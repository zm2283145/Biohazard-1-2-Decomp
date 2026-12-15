// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwPlyGetNumIbufRoom.c */
/* CRI Sofdec player: free room in the input buffer.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c. */
#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

/* How many bytes are free in the input buffer. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetNumIbufRoom
int mwPlyGetNumIbufRoom(MwsfdPly *ply) {
    SfdBufStat stat;

    SFD_GetWritePtr(ply->sfd, &stat);
    return stat.ck0.len + stat.ck1.len;
}

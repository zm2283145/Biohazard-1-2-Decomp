// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwPlyGetFsizeByte.c */
/* CRI Sofdec player: the movie file's size.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c. */
#include "cri/cri_mwsfd.h"

/* The size of the movie file in bytes, 0 without a stream. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetFsizeByte
int mwPlyGetFsizeByte(MwsfdPly *ply) {
    int len;
    void *stm = ply->stm;

    if (stm == 0) {
        return 0;
    }
    MWSTM_GetFsizeByte(stm, &len);
    return len;
}

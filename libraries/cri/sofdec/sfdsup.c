// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdsup.c */
/* CRI Sofdec supply element: the movie's input.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdsup.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Supply element: its buffer is always prepared. */
// src: DW4 src/cri/sfdsup.c sfsup_ExecServer
int sfsup_ExecServer(SfdPly *hn) {
    SFBUF_SetPrepFlg(hn, hn->trn[0].bufOut[0], 1);
    return 0;
}

/* Supply element: moves the write position of the movie's input on. */
// src: DW4 src/cri/sfdsup.c sfsup_AddWrite
void sfsup_AddWrite(SfdPly *hn, int len, int tail) {
    SFBUF_RingAddWrite(hn, hn->trn[0].bufOut[0], len, tail);
}

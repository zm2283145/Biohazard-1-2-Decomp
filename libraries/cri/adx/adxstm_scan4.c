// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxstm_scan4.c */
/* CRI ADX file streams (ADXSTM): the position and the end.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxstm.c. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */

/* Sets the next sector to read, at most the end of the file; returns it. */
// src: DW4 src/cri/adxstm.c ADXSTM_Seek
int ADXSTM_Seek(AdxStmObj *stm, int pos) {
    int size = stm->fsize;

    stm->curpos = pos;
    if (size < pos * 2048) {
        stm->curpos = size / 2048 + (size - size / 2048 * 2048 > 0);
    }
    return stm->curpos;
}

/* A negative sector puts the end of the stream at the end of the file. */
// src: DW4 src/cri/adxstm.c ADXSTM_SetEos
void ADXSTM_SetEos(AdxStmObj *stm, int eos) {
    int size;

    if (eos >= 0) {
        stm->eos = eos;
        return;
    }
    /* the sectors of the file, rounded up */
    size = stm->fsize;
    stm->eos = size / 2048 + (size - size / 2048 * 2048 > 0);
}

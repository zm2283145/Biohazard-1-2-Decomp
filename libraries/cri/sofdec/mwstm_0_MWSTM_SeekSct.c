// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwstm_0_MWSTM_SeekSct.c */
/* CRI Sofdec file stream: moving its read position.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */

enum {
    MWSTM_SEEK_SET = 0,
    MWSTM_SEEK_CUR = 1,
    MWSTM_SEEK_END = 2
};

/* Moves the read position by sectors, from the start, the current position or the end of the file. */
// src: DW4 src/cri/mwstm.c MWSTM_SeekSct
int MWSTM_SeekSct(AdxStmObj *stm, int ofst, int whence) {
    if (whence == MWSTM_SEEK_SET) {
        ADXSTM_Seek(stm, ofst);
    } else if (whence == MWSTM_SEEK_CUR) {
        ADXSTM_Seek(stm, ADXSTM_Tell(stm) + ofst);
    } else if (whence == MWSTM_SEEK_END) {
        ADXSTM_Seek(stm, (ADXSTM_GetFileLen(stm) + ADXSTM_SCT_LEN - 1) / ADXSTM_SCT_LEN + ofst);
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adxstm_f2.c */
/* CRI ADX file streams: creating one on an open file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxstm.c. */
#define adxstmf_nrml_num D_00200EA4
#define adxstmf_nrml_ofst D_00200EA0
#include "cri/adxstm_ob.h" /* Outbreak's layout */

extern int adxstmf_nrml_ofst;
extern int adxstmf_nrml_num;
extern AdxStmObj adxstmf_obj[ADXSTM_MAX_OBJ];

void ADXSTMF_SetupHandleMember(AdxStmObj *stm, CvFsHandle *fd, int fofst, int fsize, SfdSj *sj);

/* Takes the first free normal stream (not a real-time one) and sets it up to read part of an open file into sj. 0
   when none is free. */
// src: DW4 src/cri/adxstm.c ADXSTMF_CreateCvfs
AdxStmObj *ADXSTMF_CreateCvfs(CvFsHandle *fd, int fofst, int fsize, SfdSj *sj) {
    AdxStmObj *stm;
    int i;

    stm = 0;
    for (i = 0; i < adxstmf_nrml_num; i++) {
        stm = &adxstmf_obj[adxstmf_nrml_ofst + i];
        if (stm->used == 0) {
            break;
        }
    }
    if (i == adxstmf_nrml_num) {
        return 0;
    }
    ADXSTMF_SetupHandleMember(stm, fd, fofst, fsize, sj);
    return stm;
}

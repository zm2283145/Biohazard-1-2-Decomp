// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_CloseAll.c */
/* CRI ADXF: closing every file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c. */
#include "cri/cri_adxf.h"
#include "cri/adxstm.h"

#define ADXF_HANDLE_COUNT 16

struct AdxfHandle {
    signed char used;
    signed char stat;
    signed char sjflag;
    signed char stopnw;
    AdxStmObj *stm;
    SfdSj *sj;
    int fsize_sct;
    int fsize_byte;
    int ofst;
    int rqsct_ofst;
    int rqsct;
    int rdsct;
    void *buf;
    int bsize;
    int rqrdsct;
    int skpsct;
    void *dir;
    const char *fname;
    int stm_ofst;
    int stm_nsct;
};

extern AdxfHandle adxf_obj[ADXF_HANDLE_COUNT];

/* Closes every open file. */
// src: DW4 src/cri/adxf.c ADXF_CloseAll
void ADXF_CloseAll(void) {
    int i;
    AdxfHandle *adxf;
    adxf = adxf_obj;
    for (i = ADXF_HANDLE_COUNT - 1; i >= 0; i--, adxf++) {
        if (adxf->used == 1) {
            ADXF_Close(adxf);
        }
    }
}

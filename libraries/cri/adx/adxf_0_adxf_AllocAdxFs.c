// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_adxf_AllocAdxFs.c */
/* CRI ADXF: finding a free handle.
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

/* The first free handle, or 0. */
// src: DW4 src/cri/adxf.c adxf_AllocAdxFs
AdxfHandle *adxf_AllocAdxFs(void) {
    AdxfHandle *found = 0;
    int i;
    for (i = 0; i < ADXF_HANDLE_COUNT; i++) {
        if (adxf_obj[i].used == 0) {
            found = &adxf_obj[i];
            break;
        }
    }
    return found;
}

// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > system > dtr.c */
/* CRI DTR: copies data from one stream joint to another, between the main memory and the IOP's, by DMA.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/dtr.c. */
#define ADXMSG_PrintErr scePrintf
#include "cri/string_2.h"
#include "cri/dtr.h"
#include "sdk/libkernl.h"
#include "sdk/sif.h"

struct DtrObj {
    signed char used;       /* 0x00 */
    signed char stat;       /* 0x01 */
    signed char transfer;   /* 0x02 */
    char rsv;               /* 0x03 */
    SfdSj *sjs;             /* 0x04 */
    SfdSj *sjd;             /* 0x08 */
    SfdSjChunk cks;         /* 0x0c */
    SfdSjChunk ckd;         /* 0x14 */
    sceSifDmaData dma;      /* 0x1c */
    unsigned int dmaid;     /* 0x2c */
    int srclin;             /* 0x30 */
    int dstlin;             /* 0x34 */
    int unit;               /* 0x38 */
    int total;              /* 0x3c */
};

extern int dtr_init_cnt;
DtrObj dtr_obj[32] = {0};

char D_0021E560[24] = "\104\124\122\137\111\156\151\164\072\040\151\156\040\050\045\144\051\012";

char D_0021E578[16] = "DTR_Init: out\n";

/* The handle's state: 1 while it is copying, 0 when stopped. */
// src: DW4 src/cri/dtr.c DTR_GetStat
signed char DTR_GetStat(DtrObj *dtr) {
    return dtr->stat;
}

extern char D_0021E560[];
extern char D_0021E578[];

/* Clears the handles when the first user starts the library. */
// src: DW4 src/cri/dtr.c DTR_Init
void DTR_Init(void) {
    ADXMSG_PrintErr(D_0021E560 /* "DTR_Init: in (%d)\n" */, dtr_init_cnt);
    if (dtr_init_cnt == 0) {
        memset(dtr_obj, 0, sizeof(dtr_obj));
    }
    dtr_init_cnt++;
    ADXMSG_PrintErr(D_0021E578 /* "DTR_Init: out\n" */);
}

/* Counts a user of the library out. */
// src: DW4 src/cri/dtr.c DTR_Finish
void DTR_Finish(void) {
    dtr_init_cnt--;
}

/* Gives a handle back. */
// src: DW4 src/cri/dtr.c DTR_Destroy
void DTR_Destroy(DtrObj *dtr) {
    SJCRS_Lock();
    dtr->used = 0;
    SJCRS_Unlock();
}

/* Starts copying and sets the count of copied bytes to 0. */
// src: DW4 src/cri/dtr.c DTR_Start
void DTR_Start(DtrObj *dtr) {
    dtr->total = 0;
    dtr->stat = 1;
}

/* Stops copying: waits for the running DMA and gives both chunks back to their stream joints. */
// src: DW4 src/cri/dtr.c DTR_Stop
void DTR_Stop(DtrObj *dtr) {
    dtr->stat = 0;
    if (dtr->transfer == 1) {
        while (sceSifDmaStat(dtr->dmaid) >= 0) {
        }
        dtr->sjs->vtbl->putChunk(dtr->sjs, SJ_LIN_FREE, &dtr->cks);
        dtr->cks.data = 0;
        dtr->cks.len = 0;
        dtr->sjd->vtbl->putChunk(dtr->sjd, SJ_LIN_DATA, &dtr->ckd);
        dtr->ckd.data = 0;
        dtr->ckd.len = 0;
        dtr->total += dtr->cks.len; /* @bug: the length has just been set to 0 */
        dtr->transfer = 0;
    }
}

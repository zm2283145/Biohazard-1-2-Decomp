// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > system > dtx_scan.c */
/* CRI DTX: blocks of data passed back and forth between the main processor and the IOP; one step of a transfer.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/dtx.c. */
#include "cri/dtx.h"
#include "sdk/libkernl.h"
#include "sdk/sif.h"

typedef struct DtxPeer {
    char pad0[60];
    int count;
} DtxPeer;

struct DtxObj {
    signed char used;       /* 0x00 */
    signed char state;      /* 0x01 */
    signed char flag;       /* 0x02 */
    char rsv;               /* 0x03 */
    int server;             /* 0x04 */
    int count;              /* 0x08 */
    char *eewk;             /* 0x0c */
    int size;               /* 0x10 */
    DtxPeer *peer;          /* 0x14 */
    int iopwk;              /* 0x18 */
    int wklen;              /* 0x1c */
    DtxCbf recv;            /* 0x20 */
    void *recv_obj;         /* 0x24 */
    DtxCbf send;            /* 0x28 */
    void *send_obj;         /* 0x2c */
    sceSifDmaData dma;      /* 0x30 */
    unsigned int dmaid;     /* 0x40 */
};

extern DtxObj dtx_clnt[8];

int dtx_exechndl_cnt = 0;

/* The handle of transfer number id (0 to 7), 0 for a higher number. */
// src: DW4 src/cri/dtx.c DTX_Open
DtxObj *DTX_Open(unsigned int id) {
    if (id >= 8) {
        return 0;
    }
    return &dtx_clnt[id];
}

/* One step of a transfer: hands a block that has come back from the IOP to the receive function, then has the send
   function fill the next one and sends it by DMA. */
// src: DW4 src/cri/dtx.c DTX_ExecHndl
void DTX_ExecHndl(DtxObj *dtx) {
    dtx_exechndl_cnt++;
    if (dtx->state == 1) {
        if (dtx->count < dtx->peer->count) {
            InvalidDCache(dtx->eewk, dtx->eewk + dtx->size - 1);
            dtx->recv(dtx->recv_obj, dtx->eewk, dtx->size);
            dtx->count = dtx->peer->count;
            dtx->state = 0;
        }
    }
    if (dtx->state == 0 && dtx->flag == 1) {
        if (dtx_send_sw == 1) {
            dtx->send(dtx->send_obj, dtx->eewk, dtx->size);
            dtx->count++;
            dtx->peer->count = dtx->count;
            SyncDCache(dtx->eewk, dtx->eewk + dtx->size - 1);
            InvalidDCache(dtx->eewk, dtx->eewk + dtx->size + 63);
            dtx->dma.data = (unsigned int)dtx->eewk & 0x0fffffff;
            dtx->dma.addr = dtx->iopwk;
            dtx->dma.size = dtx->wklen;
            dtx->dma.mode = 0;
            dtx->dmaid = sceSifSetDma(&dtx->dma, 1);
            dtx->state = 1;
        }
    }
}

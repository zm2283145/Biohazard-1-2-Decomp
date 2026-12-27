// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > system > dtx.c */
/* CRI DTX: blocks of data passed back and forth between the main processor and the IOP; the calls that create and
   end a transfer.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/dtx.c. */
#define dtx_rpc_client dtx_cd
#include "cri/stdio_2.h"
#include "cri/string_2.h"
#include "cri/dtx.h"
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

int dtx_def_sndcbf_cnt = 0;
extern sceSifClientData dtx_rpc_client;
extern int dtx_sbuf[64];
extern int dtx_rbuf[64];

int dtx_def_rcvcbf_cnt = 0;

char Hello_from_EE_d[24] = "Hello from EE (%d)";

/* Has the IOP create its side of a transfer; returns the IOP's handle. */
// src: DW4 src/cri/dtx.c dtx_create_rmt
int dtx_create_rmt(unsigned int id, char *eewk, int iopwk, int wklen) {
    dtx_sbuf[0] = id;
    dtx_sbuf[1] = (int)eewk;
    dtx_sbuf[2] = iopwk;
    dtx_sbuf[3] = wklen;
    sceSifCallRpc(&dtx_rpc_client, 2, 0, dtx_sbuf, 0x10, dtx_rbuf, 4, 0, 0);
    return dtx_rbuf[0];
}

/* Has the IOP end its side of a transfer. */
// src: DW4 src/cri/dtx.c dtx_destroy_rmt
void dtx_destroy_rmt(int server) {
    dtx_sbuf[0] = server;
    sceSifCallRpc(&dtx_rpc_client, 3, 0, dtx_sbuf, 4, dtx_rbuf, 0, 0, 0);
}

/* Receive function of a transfer without one: counts the calls. */
// src: DW4 src/cri/dtx.c dtx_def_rcvcbf
void dtx_def_rcvcbf(void *obj, void *buf, int size) {
    dtx_def_rcvcbf_cnt++;
}

/* Send function of a transfer without one: fills the block with 0xAA and a greeting with a running number. */
// src: DW4 src/cri/dtx.c dtx_def_sndcbf
void dtx_def_sndcbf(void *obj, void *buf, int size) {
    int i;
    for (i = 0; i < size; i++) {
        ((char *)buf)[i] = 0xAA;
    }
    sprintf(buf, Hello_from_EE_d, dtx_def_sndcbf_cnt);
    dtx_def_sndcbf_cnt++;
}

/* Takes the send and receive functions out of a transfer. */
// src: DW4 src/cri/dtx.c DTX_Close
void DTX_Close(DtxObj *dtx) {
    dtx->recv = 0;
    dtx->recv_obj = 0;
    dtx->send = 0;
    dtx->send_obj = 0;
}

/* Waits until a transfer is at rest, ends the IOP's side and clears the handle. */
// src: DW4 src/cri/dtx.c DTX_Destroy
void DTX_Destroy(DtxObj *dtx) {
    dtx->flag = 0;
    while (dtx->state == 1) {
        DTX_ExecServer();
    }
    dtx_destroy_rmt(dtx->server);
    memset(dtx, 0, sizeof(DtxObj));
}

typedef void (*DtxUrpcFn)(void *obj, int *data, int nwords);
DtxUrpcFn dtx_urpc_fn[64] = {0};
int dtx_urpc_obj[64] = {0};
void SJCRS_Lock(void);
void SJCRS_Unlock(void);

/* Answers the IOP's DTX calls: creating and destroying transfers, and the user functions 0x400 and up. */
// src: DW4 src/cri/dtx.c dtx_rpc_func
void *dtx_rpc_func(unsigned int command, void *buf, int size) {
    int *data = buf;

    SJCRS_Lock();
    switch (command) {
    case 0:
    case 1:
        break;
    case 2:
        data[0] = (int)DTX_Create(data[0], (char *)data[1], data[2], data[3]);
        break;
    case 3:
        DTX_Destroy((DtxObj *)data[0]);
        break;
    default:
        if (command - 0x400 < 64 && dtx_urpc_fn[command - 0x400] != 0) {
            dtx_urpc_fn[command - 0x400]((void *)dtx_urpc_obj[command - 0x400], data, (unsigned int)size / 4);
        }
        break;
    }
    SJCRS_Unlock();
    return data;
}

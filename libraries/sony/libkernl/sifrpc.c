// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifrpc.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifrpc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define _data_table D_0023EEC0
#include "sdk/sif.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"

extern sceSifRpcState _data_table;

sceSifRpcRendPkt *_sceRpcGetFPacket(sceSifRpcState *state);

sceSifRpcRendPkt *_sceRpcGetFPacket2(sceSifRpcState *state, int index);

/* Run a queued request and send the result back: through sceSifSendCmd when the caller asked for
 * rmode, otherwise as one DMA chain of the result and the reply packet. */
// src: DW4 src/sony/libkernl/sifrpc.c sceSifExecRequest
void sceSifExecRequest(sceSifServeData *serve)  {
    sceSifDmaData dmat[2];
    int size = 0;
    void *rec;
    sceSifRpcRendPkt *rend;
    int n;
    int delay;
    unsigned int id;

    rec = serve->func(serve->fno, serve->buff, serve->size);
    if (rec) {
        size = serve->rsize;
    }
    if (serve->size > 0) {
        sceSifWriteBackDCache(serve->buff, serve->size);
    }
    if (size > 0) {
        sceSifWriteBackDCache(rec, size);
    }
    DIntr();
    if (serve->rid & SIF_RPC_PKT_CLIENT) {
        rend = _sceRpcGetFPacket2(&_data_table, serve->rid >> 16);
    } else {
        rend = _sceRpcGetFPacket(&_data_table);
    }
    EIntr();
    rend->cid = SIF_CMD_RPC_CALL;
    rend->client = (unsigned int)serve->client;
    if (serve->rmode) {
        while (!sceSifSendCmd(SIF_CMD_RPC_END, rend, SIF_CMD_PACKET_SIZE, rec, (void *)serve->receive, size)) {
        }
        return;
    }
    rend->rpc_id = 0;
    rend->rec_id = 0;
    n = 0;
    if (size > 0) {
        n = 1;
        dmat[0].data = (unsigned int)rec;
        dmat[0].addr = serve->receive;
        dmat[0].size = size;
        dmat[0].mode = 0;
    }
    dmat[n].data = (unsigned int)rend;
    dmat[n].addr = serve->paddr;
    dmat[n].size = SIF_CMD_PACKET_SIZE;
    dmat[n].mode = 0;
    n++;
    do {
        id = sceSifSetDma(dmat, n);
        if (!id) {
            delay = 0x100000;
            while (delay--) {
            }
        }
    } while (!id);
}

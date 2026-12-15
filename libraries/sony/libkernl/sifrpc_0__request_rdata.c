// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifrpc_0__request_rdata.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifrpc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "sdk/sif.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"
#define RETRY_CLOCK 0x800

void _request_rdata(sceSifRpcOtherDataPkt *request, sceSifRpcState *state);

sceSifRpcRendPkt *_sceRpcGetFPacket(sceSifRpcState *state);

sceSifRpcRendPkt *_sceRpcGetFPacket2(sceSifRpcState *state, int index);

int _alarm_rdata(int id, int scheduled, int actual, void *arg);

/* The IOP asks for data from EE memory: send it with the reply. */
// src: DW4 src/sony/libkernl/sifrpc.c _request_rdata
void _request_rdata(sceSifRpcOtherDataPkt *request, sceSifRpcState *state)  {
    sceSifRpcRendPkt *rend;

    if (request->rpch.rec_id & SIF_RPC_PKT_CLIENT) {
        rend = _sceRpcGetFPacket2(state, request->rpch.rec_id >> 16);
    } else {
        rend = _sceRpcGetFPacket(state);
    }
    rend->pkt_addr = (unsigned int)request->rpch.pkt_addr;
    rend->client = (unsigned int)request->req.recv;
    rend->cid = SIF_CMD_RPC_RDATA;
    rend->req.rdata.src = request->req.src;
    rend->req.rdata.dest = request->req.dest;
    rend->req.rdata.size = request->req.size;
    if (!isceSifSendCmd(SIF_CMD_RPC_END, rend, SIF_CMD_PACKET_SIZE, (void *)request->req.src,
                        (void *)request->req.dest, request->req.size)) {
        iSetTimerAlarm(RETRY_CLOCK, _alarm_rdata, rend);
    }
}

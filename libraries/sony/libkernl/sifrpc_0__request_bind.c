// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifrpc_0__request_bind.c */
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

void _request_bind(sceSifRpcBindPkt *bind, sceSifRpcState *state);

sceSifRpcRendPkt *_sceRpcGetFPacket(sceSifRpcState *state);

sceSifServeData *_search_svdata(unsigned int sid, sceSifRpcState *state);

int _alarm_bind(int id, int scheduled, int actual, void *arg);

/* The IOP asks to bind to an EE server: answer with the server, retrying from an alarm while the
 * send fails. */
// src: DW4 src/sony/libkernl/sifrpc.c _request_bind
void _request_bind(sceSifRpcBindPkt *bind, sceSifRpcState *state)  {
    sceSifRpcRendPkt *rend;
    sceSifServeData *serve;

    rend = _sceRpcGetFPacket(state);
    rend->pkt_addr = (unsigned int)bind->rpch.pkt_addr;
    rend->client = (unsigned int)bind->req.client;
    rend->cid = SIF_CMD_RPC_BIND;
    serve = _search_svdata(bind->req.sid, state);
    if (serve == 0) {
        rend->req.bind.serve = 0;
        rend->req.bind.buff = 0;
    } else {
        rend->req.bind.serve = serve;
        rend->req.bind.buff = serve->buff;
    }
    if (!isceSifSendCmd(SIF_CMD_RPC_END, rend, SIF_CMD_PACKET_SIZE, 0, 0, 0)) {
        iSetTimerAlarm(RETRY_CLOCK, _alarm_bind, rend);
    }
}

// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifrpc_0__request_call.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifrpc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define iWakeupThread interrupt_wakeup_thread_or_defer_current_thread_candidate
#include "sdk/sif.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"

void _request_call(sceSifRpcCallPkt *call);

/* The IOP calls an EE server: queue the request and wake the serving thread if it sleeps. */
// src: DW4 src/sony/libkernl/sifrpc.c _request_call
void _request_call(sceSifRpcCallPkt *call)  {
    sceSifServeData *serve = call->req.serve;
    sceSifQueueData *queue = serve->base;

    if (queue->start == 0) {
        queue->start = serve;
    } else {
        ((sceSifServeData *)queue->end)->next = serve;
    }
    queue->end = serve;
    serve->paddr = (unsigned int)call->rpch.pkt_addr;
    serve->client = call->req.client;
    serve->fno = call->req.fno;
    serve->size = call->req.ssize;
    serve->receive = call->req.receive;
    serve->rsize = call->req.rsize;
    serve->rmode = call->req.rmode;
    serve->rid = call->rpch.rec_id;
    if (queue->key >= 0 && queue->active == 0) {
        iWakeupThread(queue->key);
    }
}

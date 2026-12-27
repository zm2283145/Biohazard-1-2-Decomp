// cc: mwcps2-3.0b52-030722 -O4,p
/* BOTH GAMES | online > connection > ave_rpc_bind.c */
/* The AVE TCP RPC: binding and calling it.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/ave01.c. */
#include "capcom/common_9.h"
#include "capcom/sif_2.h"
#include "capcom/ave.h"

extern int Inet_rpc_sema[4];

extern s16 Inet_rpc_non_blocking_call_result[8];

extern s16 Inet_rpc_non_blocking_call_enable[8];

extern AveWrapBuf SifRpcWork;

extern SifClientData Ave_wrap_sif;

int sceSifCallRpc();

/* Ave_SifBindRpc: AVE TCP network module, processor link (SIF) bind remote call (RPC).
   Creates the RPC semaphore if needed and binds to the network library's RPC server, retrying until it is there.
   match: the volatile count of 65536 between tries is the original's busy wait; without volatile it is removed.
   Both games. */
// src: MH1 0x00233B10
s16 Ave_SifBindRpc(void) {
    struct SemaParam sp;
    volatile int i;

    if (Inet_rpc_sema[0] == 0) {
        memset(&sp, 0, sizeof(sp));
        sp.initCount = 1;
        sp.maxCount = 1;
        Inet_rpc_sema[0] = CreateSema(&sp);
    }
    Inet_rpc_non_blocking_call_enable[0] = 0;
    Inet_rpc_non_blocking_call_result[0] = 0;
    for (;;) {
        if (sceSifBindRpc(&Ave_wrap_sif, AVE_WRAP_RPC_ID, 0) >= 0 && Ave_wrap_sif.serve != 0) {
            break;
        }
        i = 0x10000;
        while (i != 0) {
            i--;
        }
    }
    return 0;
}

#ifdef VERSION_F1_US
/* Ave_SifCallRpc: AVE TCP network module, processor link (SIF) call remote call (RPC).
   Calls the network library through RPC and waits for the answer. send and recv are not used: what is sent is
   always SifRpcSend and the reply always SifRpcRecv.
   US and PAL builds. */
int Ave_SifCallRpc(int cmd, void *send, int ssize, void *recv, int rsize) {
    return sceSifCallRpc(&Ave_wrap_sif, cmd, 0, &SifRpcSend, (16 - ssize % 16) + ssize, &SifRpcRecv,
                         (16 - rsize % 16) + rsize, 0, 0);
}
#else
/* Ave_SifCallRpc: AVE TCP network module, processor link (SIF) call remote call (RPC).
   Calls the network library through RPC, waiting for the answer, or without waiting when non-blocking calls are
   on.
   Both games. */
// src: MH1 0x00233C10
s16 Ave_SifCallRpc(int cmd, int ssize, int rsize) {
    int r;

    if (Inet_rpc_non_blocking_call_enable[0] != 0) {
        return Ave_SifCallRpcNb(cmd, ssize, rsize);
    }
    r = sceSifCallRpc(&Ave_wrap_sif, cmd, 0, &SifRpcWork, (16 - ssize % 16) + ssize, &SifRpcWork,
                      (16 - rsize % 16) + rsize, 0, 0);
    if (r < 0) {
        return AVE_ERR_RPC;
    }
    return SifRpcWork.result.code;
}

/* Starts a non-blocking RPC call to the network library; returns AVE_ERR_RPC when the previous one is still running
   or the call fails.
   Both games. */
// src: MH1 0x00233CD0
s16 Ave_SifCallRpcNb(int cmd, int ssize, int rsize) {
    int r;

    if (Ave_SifCallRpcEnd() == 0) {
        return AVE_ERR_RPC;
    }
    r = sceSifCallRpc(&Ave_wrap_sif, cmd, 1, &SifRpcWork, (16 - ssize % 16) + ssize, &SifRpcWork,
                      (16 - rsize % 16) + rsize, 0, 0);
    if (r < 0) {
        return AVE_ERR_RPC;
    }
    return 0;
}
#endif

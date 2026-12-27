/* BOTH GAMES | online > connection > ave_rpc_semaphore.c */
/* The AVE TCP RPC: its semaphore and closing a socket.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/ave01.c. */
#include "capcom/common_9.h"
#include "capcom/ave.h"

extern int Inet_rpc_sema[4];

extern AveWrapBuf SifRpcWork;

int WaitSema();

int SignalSema();



/* Ave_SifCallRpcSemaWait: AVE TCP network module, processor link (SIF) call remote call (RPC) semaphore wait.
   Waits for the semaphore that guards the network RPC buffer.
   Both games. */
// src: MH1 0x00233DD0
void Ave_SifCallRpcSemaWait(void) {
    WaitSema(Inet_rpc_sema[0]);
}

/* Ave_SifCallRpcSemaSignal: AVE TCP network module, processor link (SIF) call remote call (RPC) semaphore signal.
   Releases the semaphore that guards the network RPC buffer.
   Both games. */
// src: MH1 0x00233DE0
void Ave_SifCallRpcSemaSignal(void) {
    SignalSema(Inet_rpc_sema[0]);
}

#ifndef VERSION_F1_US   /* in regional/network for the US and PAL builds */
/* Ave_TcpClose: AVE TCP network module, TCP close.
   Asks the network library to close a TCP socket and returns its result.
   Both games. */
// src: MH1 0x00234110
s16 Ave_TcpClose(s16 sock) {
    s16 r;

    Ave_SifCallRpcSemaWait();
    SifRpcWork.data.tcpIo.sock = sock;
    r = Ave_SifCallRpc(AVE_FN_TCP_CLOSE, 34, 32);
    Ave_SifCallRpcSemaSignal();
    return r;
}
#endif

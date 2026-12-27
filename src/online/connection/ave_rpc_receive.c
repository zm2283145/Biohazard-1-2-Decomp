// cc: mwcps2-3.0b52-030722 -O4,p
/* BOTH GAMES | online > connection > ave_rpc_receive.c */
/* The AVE TCP RPC: receiving from a socket.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/ave03.c. */
#include "capcom/common_9.h"
#include "capcom/ave.h"

extern AveWrapBuf SifRpcWork;

void *memcpy();

void FlushCache();

#ifndef VERSION_F1_US   /* in regional/network for the US and PAL builds */
/* Reads up to len bytes (at most 970 at a time) from a TCP socket into buf and returns the count.
   Both games. */
// src: MH1 0x002343D0
int Ave_TcpRecv(s16 sock, void *buf, int len) {
    int r;
    AvePayload *p;
    int n;
    s16 l;

    l = len;
    if (l <= 0) {
        return 0;
    }
    Ave_SifCallRpcSemaWait();
    if (l > AVE_TCP_CHUNK_MAX) {
        len = AVE_TCP_CHUNK_MAX;
    }
    l = len;
    p = &SifRpcWork.data;
    p->tcpIo.sock = sock;
    p->tcpIo.len = len;
    r = Ave_SifCallRpc(AVE_FN_TCP_RECV, l + 38, l + 38);
    FlushCache(0);
    if ((s16)r < 0) {
        Ave_SifCallRpcSemaSignal();
        return r;
    }
    n = SifRpcWork.result.len;
    if (n <= l) {
        len = (s16)n;
    }
    if (0 < (s16)len) {
        memcpy(buf, p->tcpIo.data, (s16)len);
    }
    Ave_SifCallRpcSemaSignal();
    return len;
}
#endif

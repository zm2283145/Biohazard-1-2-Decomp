// cc: mwcps2-3.0b52-030722 -O3,p -str readonly
/* BOTH GAMES | online > connection > ave_tcp_send.c */
/* The AVE TCP RPC: sending on a socket.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cpinet01.c. */
#include "capcom/common_9.h"
#include "capcom/ave.h"

extern AveWrapBuf SifRpcWork;
/* match: the original reaches the call's second argument word and its payload through symbols of their own, not
   as members of SifRpcWork; written as members, the addresses are built differently (2 more instructions). */
extern s32 SifRpcWork_arg1[];     /* SifRpcWork.arg[1] */
extern AvePayload SifRpcWork_payload; /* SifRpcWork.data */

void *memcpy();

#ifndef VERSION_F1_US   /* in regional/network for the US and PAL builds */
/* match: the pause between two parts of a long send is seven nops in the loop body; plain C has no way to ask for
   them. */
#define AVE_WAIT() __asm__ volatile ("nop\n nop\n nop\n nop\n nop\n nop\n nop")

/* Ave_TcpSend: AVE TCP network module, TCP send.
   Sends len bytes on a TCP socket, at most 970 per call, and returns the last call's result.
   match: the wait between parts counts a volatile to 10000, which the compiler would otherwise remove.
   Both games. */
// src: MH1 0x00234180
int Ave_TcpSend(s16 sock, u8 *buf, s16 len) {
    int r;
    AvePayload *p;
    s16 n;
    volatile int wait;

    Ave_SifCallRpcSemaWait();
    p = &SifRpcWork_payload;
    r = 0;
    p->tcpIo.sock = sock;
    while (0 < len) {
        if (len > AVE_TCP_CHUNK_MAX) {
            n = AVE_TCP_CHUNK_MAX;
        } else {
            n = len;
        }
        p->tcpIo.len = n;
        memcpy(p->tcpIo.data, buf, n);
        SifRpcWork.arg[0] = 0;
        SifRpcWork_arg1[0] = 0;
        r = Ave_SifCallRpc(AVE_FN_TCP_SEND, n + 38, n + 38);
        if (r < 0) {
            Ave_SifCallRpcSemaSignal();
            return r;
        }
        len -= n;
        buf += n;
        if (len <= 0) {
            break;
        }
        wait = 0;
        while (wait < 10000) {
            wait++;
            AVE_WAIT();
        }
    }
    Ave_SifCallRpcSemaSignal();
    return r;
}
#endif

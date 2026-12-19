// cc: mwcps2-3.0b52-030722 -O3,p -str readonly
/* BOTH GAMES | online > connection > cpinet_own.c */
/* Outbreak's own CpInet helpers (compiled -O3,p, unlike the MH1 files around them): TCP abort and delete
   after CpInetTcpClose (cpinet_tcp_close.c), and the HTTP thread's wait. */
#include "common.h"

s16 Ave_TcpAbort(s16 sock);
s16 Ave_TcpDelete(s16 sock);
s32 common_error(s32 r);

s32 CpInetTcpDelete(s32 *sock);
void CpInetDelayThread(s32 ms);

/* CpInetTcpAbort: network layer, TCP abort.
   Aborts a TCP socket; AVE's result is passed back unchanged.
   Both games. */
s32 CpInetTcpAbort(s32 sock) {
    return common_error((s16)Ave_TcpAbort((s16)sock));
}

/* CpInetTcpDelete: network layer, TCP delete.
   Deletes *sock (when open) and marks it closed.
   Both games. */
s32 CpInetTcpDelete(s32 *sock) {
    s32 r = 0;
    s32 t;

    t = *sock;
    if (0 <= t) {
        r = (s16)Ave_TcpDelete((s16)t);
        *sock = -1;
        r = common_error(r);
    } else {
        *sock = -1;
    }
    return r;
}

/* The HTTP thread's pause between polls.
   Both games. */
void http_wait_thread(void) {
    CpInetDelayThread(0x40);
}

/* CpInetHttpSignalThread: network layer, HTTP signal thread.
   Waits 64 ticks to let the HTTP thread run.
   Both games. */
// src: MH1 0x002378C0
void CpInetHttpSignalThread(void) {
    CpInetDelayThread(64);
}

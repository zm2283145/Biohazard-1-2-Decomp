// cc: mwcps2-3.0b52-030722 -O4,p
/* BOTH GAMES | online > connection > cpinet_tcp_close.c */
/* CpInet: closes a TCP socket and invalidates the handle.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cpinet14.c. */
#include "capcom/types_4.h"

int Ave_TcpClose();

int common_error(int);

/* CpInetTcpClose: network layer, TCP close.
   Closes a TCP socket, sets the handle to -1 and returns any error.
   Both games. */
// src: MH1 0x002358E0
int CpInetTcpClose(int *sock) {
    int r = 0;
    int t;

    t = *sock;
    if (0 <= t) {
        r = (s16)Ave_TcpClose((s16)t);
        *sock = -1;
        r = common_error(r);
    } else {
        *sock = -1;
    }
    return r;
}

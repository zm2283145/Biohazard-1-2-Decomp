/* BOTH GAMES | online > connection > cpinet_tcp_receive.c */
/* CpInet: TCP receive.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cpinet10.c. */
#include "capcom/types_4.h"

int Ave_TcpRecv();

int common_error(int);

/* Receives up to len bytes from a TCP socket into buf; AVE's result is passed back unchanged.
   Both games. */
// src: MH1 0x00235850
int CpInetTcpRecv(int sock, void *buf, int len) {
    return common_error((s16)Ave_TcpRecv((s16)sock, buf, len));
}

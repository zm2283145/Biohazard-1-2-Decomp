// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > sony > libhttp > func_00C0A570.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp): sceHTTPLibAbortIO aborts the connection's socket.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C0A570.c. */
#include "http/scehttp_2.h"

int sceNetGlueAbort(int sock);

// src: PES6 src/overlays/https/func_00C0A570.c func_00C0A570
int sceHTTPLibAbortIO(struct sceHTTPClient *conn) {
    if (conn->sock != -1) {
        sceNetGlueAbort(conn->sock);
    }
    return 0;
}

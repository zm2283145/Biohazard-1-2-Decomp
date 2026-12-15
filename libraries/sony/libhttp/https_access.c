// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > sony > libhttp > https_access.c */
/* NETHTTP.BIN: Sony's HTTPS layer (libhttps over SSL-C): small accessors. The names are the game's symbol lists'
   (Monster Hunter's symbols). */
#include "http/scehttp_2.h"

int sceHTTPSSetDefaultOption(struct sceHTTPClient *conn) {
    conn->ssl_flags = 0x1D;
    return 0;
}

int sceHTTPSClearErrnum(struct sceHTTPClient *conn) {
    conn->ssl_errnum = 0;
    return 0;
}

int sceHTTPGetSSLError(struct sceHTTPClient *conn) {
    return conn->ssl_errnum;
}

void flowpoint_output(void) {
}

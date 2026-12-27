// cc: ee-gcc2.9-991111 -Os -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libhttp > func_00C0D088.c */
/* NETHTTP.BIN: Sony's HTTPS layer (libhttps) over SSL-C.
   sceHTTPSSend: sends over TLS; a failure records error -2002.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C0D088.c. */

#include "http/client_state.h"

extern s32 SSL_write(struct ssl_st *ssl, char *buffer, s32 length);

extern u32 ERR_get_error(void);

extern int scePrintf(const char *format, ...);

const char D_0071AC70[] = "SSL_write() failed. err = 0x%x\n";

/* SSL_write() failed. err = 0x%x\n */
// src: PES6 src/overlays/https/func_00C0D088.c func_00C0D088
s32 sceHTTPSSend(HttpClient *client, char *buffer, s32 length) {
    s32 result = SSL_write(client->ssl, buffer, length);
    if (result < 0) {
        scePrintf(D_0071AC70, ERR_get_error());
        client->sslError = -2002;
    }
    return result;
}

// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCF1A8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: ssl_free_wbio_buffer.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCF1A8.c. */

#include "http/m2c.h"
#include "nethttp/sslc/ssl_obj.h"

extern void BIO_free(s32);

s32 BIO_pop(s32);

// src: PES6 src/overlays/https/func_00BCF1A8.c func_00BCF1A8
void ssl_free_wbio_buffer(void *ssl) {
    s32 bbio;
    s32 next;

    bbio = ((SslcConn *)ssl)->bbio;
    if (bbio != 0) {
        if (bbio == ((SslcConn *)ssl)->wbio) {
            next = BIO_pop(bbio);
            if (next != 0) {
                ((SslcConn *)ssl)->wbio = next;
            }
        }
        BIO_free(((SslcConn *)ssl)->bbio);
        ((SslcConn *)ssl)->bbio = 0;
    }
}

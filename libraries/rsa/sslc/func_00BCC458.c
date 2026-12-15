// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BCC458.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl3_tmp_free: frees what a handshake leaves behind: the key block, the temporary DH key and the CA name list.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCC458.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BCB8C8 ssl3_cleanup_key_block
#define func_00BCC458 ssl3_tmp_free
#include "http/ssl_lifetime.h"

extern struct X509_name_st;

extern void DH_free(DH *key);
extern void SSLCERT_NAME_free(struct X509_name_st *name);
extern void sk_pop_free(STACK *stack, void (*freeEntry)());

// src: PES6 src/overlays/https/func_00BCC458.c func_00BCC458
void ssl3_tmp_free(SSL *ssl) {
    ssl3_cleanup_key_block(ssl);
    if (ssl->s3->temporaryDH) {
        DH_free(ssl->s3->temporaryDH);
        ssl->s3->temporaryDH = 0;
    }
    if (ssl->s3->caNames) {
        sk_pop_free(ssl->s3->caNames, SSLCERT_NAME_free);
        ssl->s3->caNames = 0;
    }
}

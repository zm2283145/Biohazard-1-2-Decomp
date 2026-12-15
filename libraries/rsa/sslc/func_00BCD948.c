// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCD948.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSL_free: drops a reference to a connection and, with the last, frees its BIOs, buffers, ciphers, session,
   certificates and context reference.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCD948.c. */

#include "nethttp/sslc/mem.h"
#include "http/ssl_lifetime.h"

extern ExtraMethods *get_sslc_global(void);

extern int R_locked_add(int *count, int change, int lock, const char *file, int line);

extern char D_0071DF68[];

extern void CRYPTO_free_ex_data(STACK *methods, void *owner, CRYPTO_EX_DATA *data);

extern BIO *BIO_pop(BIO *bio);

extern int BIO_free(BIO *bio);

extern void BIO_free_all(BIO *bio);

extern void BUF_MEM_free(void *);

extern void sk_free(STACK *);

extern void ssl_clear_bad_session(SSL *);

extern void SSL_SESSION_free(void *);

extern void ssl_clear_cipher_ctx(SSL *);

extern void SSLCERT_free(void *);

extern void SSLCERT_NAME_free(void *);

extern void ssl_cert_free(Cert *);

extern void EVP_MD_CTX_free(void *);

extern void SSL_CTX_free(SSL_CTX *);

// src: PES6 src/overlays/https/func_00BCD948.c func_00BCD948
void SSL_free(SSL *s) {
    STACK *methods = get_sslc_global()->connectionMethods;
    if (R_locked_add(&s->references, -1, 15, D_0071DF68, 352) > 0) {
        return;
    }
    CRYPTO_free_ex_data(methods, s, &s->extra);
    if (s->bbio) {
        if (s->bbio == s->wbio) {
            s->wbio = BIO_pop(s->bbio);
        }
        BIO_free(s->bbio);
        s->bbio = 0;
    }
    if (s->rbio) {
        BIO_free_all(s->rbio);
    }
    if (s->wbio && s->wbio != s->rbio) {
        BIO_free_all(s->wbio);
    }
    if (s->initBuffer) {
        BUF_MEM_free(s->initBuffer);
    }
    if (s->cipherList) {
        sk_free(s->cipherList);
    }
    if (s->cipherListById) {
        sk_free(s->cipherListById);
    }
    if (s->session) {
        ssl_clear_bad_session(s);
        SSL_SESSION_free(s->session);
    }
    ssl_clear_cipher_ctx(s);
    if (s->peerCertificates) {
        sk_pop_free(s->peerCertificates, SSLCERT_free);
    }
    if (s->cert) {
        ssl_cert_free(s->cert);
    }
    if (s->additionalData) {
        EVP_MD_CTX_free(s->additionalData);
    }
    if (s->ctx) {
        SSL_CTX_free(s->ctx);
    }
    if (s->clientCA) {
        sk_pop_free(s->clientCA, SSLCERT_NAME_free);
    }
    if (s->method) {
        s->method->ssl_free(s);
    }
    R_free(s);
}

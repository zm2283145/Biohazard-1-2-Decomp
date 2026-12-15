// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BD3050.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl3_send_client_certificate: answers a certificate request: asks the application callback if no certificate is
   set, then sends the chain, or an empty one (SSL 3.0 sends an alert).
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD3050.c. */

#include "nethttp/sslc/err.h"

typedef struct x509_st X509;

typedef struct evp_pkey_st EVP_PKEY;

typedef struct {
    X509 *x509;
    EVP_PKEY *privatekey;
} CertKey;

typedef struct {
    int pad;
    CertKey *key;
} CERT;

typedef struct {
    unsigned char reserved00[0xdc];
    int (*client_cert_cb)(void *, X509 **, EVP_PKEY **);
} SSL_CTX;

typedef struct {
    unsigned char reserved00[0x16c];
    int cert_req;
} SSL3_STATE;

typedef struct {
    int version;
    unsigned char reserved04[0x14];
    int rwstate;
    unsigned char reserved1c[20];
    int state;
    unsigned char reserved34[8];
    void *init_buf;
    int init_num, init_off;
    unsigned char reserved48[12];
    SSL3_STATE *s3;
    unsigned char reserved58[0x2c];
    CERT *cert;
    unsigned char reserved88[0x54];
    SSL_CTX *ctx;
} SSL;

extern int SSL_use_certificate(SSL *, X509 *);

extern int SSL_use_PrivateKey(SSL *, EVP_PKEY *);

extern void SSLCERT_PKEY_free(EVP_PKEY *);

extern void SSLCERT_free(X509 *);

extern int ssl3_do_write(SSL *, int);

extern void ssl3_send_alert(SSL *, int, int);

extern unsigned long ssl3_output_cert_chain(SSL *, X509 *);

// src: PES6 src/overlays/https/func_00BD3050.c func_00BD3050
int ssl3_send_client_certificate(SSL *s) {
    X509 *x509 = (void *)0;
    EVP_PKEY *pkey = (void *)0;
    int i;
    unsigned long l;
    if (s->state == (0x170 | 0x1000)) {
        if (((s->cert == ((void *)0)) || (s->cert->key->x509 == ((void *)0))) ||
            (s->cert->key->privatekey == ((void *)0))) {
            s->state = 0x171 | 0x1000;
        } else {
            s->state = 0x172 | 0x1000;
        }
    }
    if (s->state == (0x171 | 0x1000)) {
        i = 0;
        if (s->ctx->client_cert_cb != ((void *)0)) {
            i = s->ctx->client_cert_cb(s, &x509, &pkey);
        }
        if (i < 0) {
            s->rwstate = 4;
            return -1;
        }
        s->rwstate = 1;
        if (((i == 1) && (pkey != ((void *)0))) && (x509 != ((void *)0))) {
            s->state = 0x171 | 0x1000;
            if ((!SSL_use_certificate(s, x509)) || (!SSL_use_PrivateKey(s, pkey))) {
                i = 0;
            }
        } else if (i == 1) {
            i = 0;
            ERR_put_error(20, 152, 106, (void *)0, 0);
        }
        if (x509 != ((void *)0)) {
            SSLCERT_free(x509);
        }
        if (pkey != ((void *)0)) {
            SSLCERT_PKEY_free(pkey);
        }
        if (i == 0) {
            if (s->version == 0x0300) {
                s->s3->cert_req = 0;
                ssl3_send_alert(s, 1, 41);
                return 1;
            } else {
                s->s3->cert_req = 2;
            }
        }
        s->state = 0x172 | 0x1000;
    }
    if (s->state == (0x172 | 0x1000)) {
        s->state = 0x173 | 0x1000;
        l = ssl3_output_cert_chain(s, (s->s3->cert_req == 2) ? ((void *)0) : (s->cert->key->x509));
        s->init_num = (int)l;
        s->init_off = 0;
    }
    return ssl3_do_write(s, 22);
}

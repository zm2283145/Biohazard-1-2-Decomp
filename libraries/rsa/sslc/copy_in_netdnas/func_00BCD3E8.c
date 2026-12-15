// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_00BCD3E8.c */
/* netdnas: drops one reference to an SSL certificate holder and frees its temporary keys, its five certificate and key
   pairs and its chain when none is left. The source path is ./ssl/ssl_cert.c. SSL-C 2.1.0, the overlay's SSL library.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCD3E8.c. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define func_006F0A40 func_006E0178
#define D_006DC358 func_006CBA90
#define func_006DD330 func_006CCA68
#define func_006F0730 func_006DFE68
#define func_00709C28 func_006F9360
#define D_00777DA8 f2_D_0074E0A8
#endif

#include "ssl/netdnas_sslc.h"

typedef struct cert_pkey_st {
    X509 *x509;           /* 0x00 */
    EVP_PKEY *privatekey; /* 0x04 */
} CERT_PKEY;              /* 0x08 */

typedef struct Cert {
    unsigned char unk00[0x20]; /* 0x00 */
    SslcRsa *rsa_tmp;          /* 0x20 */
    SslcRsa *rsa_tmp2;         /* 0x24 */
    SslcRsa *rsa_tmp3;         /* 0x28 */
    SslcDh *dh_tmp;            /* 0x2C */
    SslcDh *dh_tmp2;           /* 0x30 */
    unsigned char unk34[0xC];  /* 0x34 */
    CERT_PKEY pkeys[5];        /* 0x40 */
    STACK *cert_chain;         /* 0x68 */
    int references;            /* 0x6C */
} CERT;

/* reaches the library's installed key routine and reports "not implemented" when there is none, as D_006DC358 does */
extern void func_006DD330(EVP_PKEY *pkey);   /* likely EVP_PKEY_free */
extern char D_00777DA8[];                    /* "./ssl/../ssl/ssl_cert.c" */

/* likely: ssl_cert_free (high; ssl_cert.c line 0x4F under the certificate lock, as in ref/sslc-2.1.0; three temporary
   RSA keys, two temporary DH keys, five certificate and key pairs) */
// src: PES6 src/overlays/https/func_00BCD3E8.c func_00BCD3E8
void func_006FD3A0(CERT *c) {
    int i;
    i = func_006F0730(&c->references, -1, 13, D_00777DA8, 79);
    if (i > 0) {
        return;
    }
    if (c->rsa_tmp) {
        func_006F66E8(c->rsa_tmp);
    }
    if (c->rsa_tmp2) {
        func_006F66E8(c->rsa_tmp2);
    }
    if (c->rsa_tmp3) {
        func_006F66E8(c->rsa_tmp3);
    }
    if (c->dh_tmp) {
        func_006E1EF0(c->dh_tmp);
    }
    if (c->dh_tmp2) {
        func_006E1EF0(c->dh_tmp2);
    }
    for (i = 0; i < 5; i++) {
        if (c->pkeys[i].x509 != NULL) {
            D_006DC358(c->pkeys[i].x509);
        }
        if (c->pkeys[i].privatekey != NULL) {
            func_006DD330(c->pkeys[i].privatekey);
        }
    }

    if (c->cert_chain != NULL) {
        func_00709C28(c->cert_chain, D_006DC358);
    }
    func_006F0A40(c);
}

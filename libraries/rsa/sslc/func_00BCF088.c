// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCF088.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl_init_wbio_buffer: creates or resets the buffering BIO used during handshakes and puts it on or takes it off
   the write chain.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCF088.c. */

#include "nethttp/sslc/err.h"

typedef struct bio_method_st BIO_METHOD;

typedef struct bio_st BIO;

extern BIO *BIO_new(BIO_METHOD *type);

extern long BIO_ctrl(BIO *bp, int cmd, long larg, char *parg);

extern long BIO_int_ctrl(BIO *bp, int cmd, long larg, int iarg);

extern BIO *BIO_push(BIO *b, BIO *append);

extern BIO *BIO_pop(BIO *b);

extern BIO_METHOD *BIO_f_buffer(void);

typedef struct ssl_st SSL;

extern struct ssl_st {
    unsigned char reserved_00[16];
    BIO *wbio;
    BIO *bbio;
    unsigned char reserved_18[216];
};

// src: PES6 src/overlays/https/func_00BCF088.c func_00BCF088
int ssl_init_wbio_buffer(SSL *s, int push) {
    BIO *bbio;
    if (s->bbio == 0) {
        bbio = BIO_new(BIO_f_buffer());
        if (bbio == 0) {
            return 0;
        }
        s->bbio = bbio;
    } else {
        bbio = s->bbio;
        if (s->bbio == s->wbio) {
            s->wbio = BIO_pop(s->wbio);
        }
    }
    (int)BIO_ctrl(bbio, 1, 0, 0);
    if ((!BIO_int_ctrl(bbio, 117, 2048, 1)) && (!BIO_int_ctrl(bbio, 117, 1, 0))) {
        ERR_put_error(20, 184, 2055, 0, 0);
        return 0;
    }
    if (push) {
        if (s->wbio != bbio) {
            s->wbio = BIO_push(bbio, s->wbio);
        }
    } else {
        if (s->wbio == bbio) {
            s->wbio = BIO_pop(bbio);
        }
    }
    return 1;
}

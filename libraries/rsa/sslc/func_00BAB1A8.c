// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAB1A8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_load_crl_file: adds the revocation lists of a PEM or DER file to the lookup's store and returns how many.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAB1A8.c. */

#include "nethttp/sslc/err.h"

typedef struct bio_method_st BIO_METHOD;

typedef struct bio_st BIO;

extern BIO_METHOD *BIO_s_file(void);

extern BIO *BIO_new(BIO_METHOD *type);

extern int BIO_free(BIO *a);

extern long BIO_ctrl(BIO *bp, int cmd, long larg, char *parg);

extern unsigned long ERR_peek_error(void);

extern void ERR_clear_error(void);

typedef struct x509_st X509;

typedef struct x509_store_st X509_STORE;

typedef struct x509_lookup_st {
    unsigned char reserved_00[16];
    X509_STORE *store_ctx;
} X509_LOOKUP;

extern int X509_STORE_add_crl(X509_STORE *ctx, X509 *x);

extern X509 *d2i_X509_CRL_bio(BIO *bp, X509 *x509);

extern void X509_CRL_free(X509 *a);

// src: PES6 src/overlays/https/func_00BAB1A8.c func_00BAB1A8
int X509_load_crl_file(X509_LOOKUP *ctx, char *file, int type) {
    int ret = 0;
    BIO *in = (void *)0;
    int i;
    int count = 0;
    X509 *x = (void *)0;
    if (file == ((void *)0)) {
        return 1;
    }
    in = BIO_new(BIO_s_file());
    if ((in == ((void *)0)) || (BIO_ctrl(in, 108, 0x01 | 0x02, file) <= 0)) {
        ERR_put_error(11, 225, 2050, (void *)0, 0);
        goto err;
    }
    if (type == 1) {
        for (;;) {
            x = PEM_read_bio_X509_CRL(in, (void *)0, (void *)0);
            if (x == ((void *)0)) {
                if ((((int)(ERR_peek_error() & 0xfffL)) == 108) && (count > 0)) {
                    ERR_clear_error();
                    break;
                } else {
                    ERR_put_error(11, 225, 2057, (void *)0, 0);
                    goto err;
                }
            }
            i = X509_STORE_add_crl(ctx->store_ctx, x);
            if (!i) {
                goto err;
            }
            count++;
            X509_CRL_free(x);
            x = (void *)0;
        }

        ret = count;
    } else if (type == 2) {
        x = d2i_X509_CRL_bio(in, (void *)0);
        if (x == ((void *)0)) {
            ERR_put_error(11, 225, 2061, (void *)0, 0);
            goto err;
        }
        i = X509_STORE_add_crl(ctx->store_ctx, x);
        if (!i) {
            goto err;
        }
        ret = i;
    } else {
        ERR_put_error(11, 225, 154, (void *)0, 0);
        goto err;
    }
err:
    if (x != ((void *)0)) {
        X509_CRL_free(x);
    }

    if (in != ((void *)0)) {
        BIO_free(in);
    }
    return ret;
}

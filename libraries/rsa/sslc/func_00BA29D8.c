// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA29D8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: BIO_new.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA29D8.c. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"
#include "nethttp/sslc/stack.h"

typedef unsigned int size_t;

typedef struct crypto_ex_data_st {
    STACK *sk;
    int dummy;
} CRYPTO_EX_DATA;

typedef struct bio_method_st {
    int type;
    char *name;
    int (*bwrite)();
    int (*bread)();
    int (*bputs)();
    int (*bgets)();
    long (*ctrl)();
    int (*create)();
    int (*destroy)();
} BIO_METHOD;

typedef struct bio_st {
    BIO_METHOD *method;
    long (*callback)(struct bio_st *, int, char *, int, long, long);
    char *cb_arg;
    int init;
    int shutdown;
    int flags;
    int retry_reason;
    int num;
    char *ptr;
    struct bio_st *next_bio;
    struct bio_st *prev_bio;
    int references;
    unsigned long num_read;
    unsigned long num_write;
    CRYPTO_EX_DATA ex_data;
} BIO;

extern int BIO_set(BIO *bio, BIO_METHOD *method);

// src: PES6 src/overlays/https/func_00BA29D8.c func_00BA29D8
BIO *BIO_new(BIO_METHOD *method) {
    BIO *ret = (void *)0;
    ret = (BIO *)R_malloc(sizeof(BIO));
    if (ret == ((void *)0)) {
        ERR_put_error(32, 103, 1 | 32, (void *)0, 0);
        return (void *)0;
    }
    if (!BIO_set(ret, method)) {
        R_free((char *)ret);
        ret = (void *)0;
    }
    return ret;
}

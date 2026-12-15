// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA2868_2.c */
/* NETHTTP.BIN: library code: scefd_puts.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA2868.c. */

#include "nethttp/sslc/stack.h"

typedef unsigned int size_t;

/* match: the calls go through labels so that gcc cannot use its built-in functions */
size_t strlen_call(const char *) __asm__("strlen");

extern size_t strlen_call(const char *);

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

extern int scefd_write(BIO *b, char *data, int len);

// src: PES6 src/overlays/https/func_00BA2868.c func_00BA2868
int scefd_puts(BIO *b, char *str) {
    return scefd_write(b, str, strlen_call(str));
}

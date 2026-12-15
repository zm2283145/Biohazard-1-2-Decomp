// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCE278.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl_bytes_to_cipher_list: turns a peer's list of cipher wire bytes into a stack of the ciphers known here.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCE278.c. */

#include "nethttp/sslc/err.h"

typedef struct stack_st STACK;

extern void sk_free(STACK *);

extern int sk_push(STACK *st, char *data);

extern void sk_zero(STACK *st);

typedef struct ssl_cipher_st SSL_CIPHER;

typedef struct ssl_method_st {
    unsigned char reserved_00[56];
    SSL_CIPHER *(*get_cipher_by_char)();
    int (*put_cipher_by_char)();
    unsigned char reserved_40[24];
} SSL_METHOD;

typedef struct ssl_st {
    unsigned char reserved_00[8];
    SSL_METHOD *method;
    unsigned char reserved_0c[188];
} SSL;

// src: PES6 src/overlays/https/func_00BCE278.c func_00BCE278
STACK *ssl_bytes_to_cipher_list(SSL *s, unsigned char *p, int num, STACK **skp) {
    SSL_CIPHER *c;
    STACK *sk;
    int i;
    int n;
    n = s->method->put_cipher_by_char((void *)0, (void *)0);
    if ((num % n) != 0) {
        ERR_put_error(20, 162, 151, (void *)0, 0);
        return (void *)0;
    }
    if ((skp == ((void *)0)) || ((*skp) == ((void *)0))) {
        sk = sk_new((void *)0);
    } else {
        sk = *skp;
        sk_zero(sk);
    }
    for (i = 0; i < num; i += n) {
        c = s->method->get_cipher_by_char(p);
        p += n;
        if (c != ((void *)0)) {
            if (!sk_push(sk, (char *)c)) {
                ERR_put_error(20, 162, 1 | 32, (void *)0, 0);
                goto err;
            }
        }
    }

    if (skp != ((void *)0)) {
        *skp = sk;
    }
    return sk;
err:
    if ((skp == ((void *)0)) || ((*skp) == ((void *)0))) {
        sk_free(sk);
    }

    return (void *)0;
}

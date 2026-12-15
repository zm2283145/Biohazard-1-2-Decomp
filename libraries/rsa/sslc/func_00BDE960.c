// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDE960.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509v3_add_ext: inserts a copy of an extension into a list, creating the list when *x is null.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDE960.c. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/stack.h"
#include "nethttp/sslc/asn1.h"

extern void sk_free(STACK *);

extern int sk_insert(STACK *sk, char *data, int where);

typedef struct X509_extension_st {
    ASN1_OBJECT *object;
    short critical;
    short netscape_hack;
    ASN1_STRING *value;
    long argl;
    char *argp;
    void (*ex_free)();
} X509_EXTENSION;

extern X509_EXTENSION *X509_EXTENSION_dup(X509_EXTENSION *ex);

extern void X509_EXTENSION_free(X509_EXTENSION *a);

/* @bug: a failure frees the whole list, including one the caller already owned. SSLeay does the same. */
// src: PES6 src/overlays/https/func_00BDE960.c func_00BDE960
STACK *X509v3_add_ext(STACK **x, X509_EXTENSION *ex, int loc) {
    X509_EXTENSION *new_ex = (void *)0;
    int n;
    STACK *sk = (void *)0;
    if ((x != ((void *)0)) && ((*x) == ((void *)0))) {
        if ((sk = sk_new((void *)0)) == ((void *)0)) {
            goto err;
        }
    } else {
        sk = *x;
    }
    n = sk->num;
    if (loc > n) {
        loc = n;
    } else if (loc < 0) {
        loc = n;
    }
    if ((new_ex = X509_EXTENSION_dup(ex)) == ((void *)0)) {
        goto err2;
    }
    if (!sk_insert(sk, (char *)new_ex, loc)) {
        goto err;
    }
    if ((x != ((void *)0)) && ((*x) == ((void *)0))) {
        *x = sk;
    }
    return sk;
err:
    ERR_put_error(11, 217, 1 | 32, (void *)0, 0);

err2:
    if (new_ex != ((void *)0)) {
        X509_EXTENSION_free(new_ex);
    }

    if (sk != ((void *)0)) {
        sk_free(sk);
    }
    return (void *)0;
}

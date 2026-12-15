// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDFEA0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_NAME_dup_stack: a stack of copies of the names in a stack.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDFEA0.c. */

#include "http/ssleay_091b_types.h"

extern int sk_push(STACK *st, char *data);

typedef struct X509_name_st {
    STACK *entries;
    int modified;
    char *bytes;
    unsigned long hash;
} X509_NAME;

extern X509_NAME *X509_NAME_dup(X509_NAME *xn);

extern void X509_NAME_free(X509_NAME *a);

// src: PES6 src/overlays/https/func_00BDFEA0.c func_00BDFEA0
STACK *X509_NAME_dup_stack(STACK *sk) {
    int i;
    STACK *ret;
    X509_NAME *name;
    ret = sk_new(0);
    for (i = 0; i < sk->num; i++) {
        name = X509_NAME_dup((X509_NAME *)sk->data[i]);
        if ((name == 0) || (!sk_push(ret, (char *)name))) {
            sk_pop_free(ret, X509_NAME_free);
            return (void *)0;
        }
    }

    return ret;
}

// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDE7C8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509v3_get_ext_by_OBJ: the index of the next extension with this object after lastpos, or -1.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDE7C8.c. */

#include "http/ssleay_091b_types.h"

extern int OBJ_cmp(ASN1_OBJECT *a, ASN1_OBJECT *b);

// src: PES6 src/overlays/https/func_00BDE7C8.c func_00BDE7C8
int X509v3_get_ext_by_OBJ(STACK *sk, ASN1_OBJECT *obj, int lastpos) {
    int n;
    X509_EXTENSION *ex;
    if (sk == 0) {
        return -1;
    }
    lastpos++;
    if (lastpos < 0) {
        lastpos = 0;
    }
    n = sk->num;
    for (; lastpos < n; lastpos++) {
        ex = (X509_EXTENSION *)sk->data[lastpos];
        if (OBJ_cmp(ex->object, obj) == 0) {
            return lastpos;
        }
    }

    return -1;
}

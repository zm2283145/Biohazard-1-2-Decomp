// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDE870.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509v3_get_ext_by_critical: the index of the next extension with this criticality after lastpos, or -1.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDE870.c. */

#include "http/ssleay_091b_types.h"

// src: PES6 src/overlays/https/func_00BDE870.c func_00BDE870
int X509v3_get_ext_by_critical(STACK *sk, int crit, int lastpos) {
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
        if ((ex->critical && crit) || ((!ex->critical) && (!crit))) {
            return lastpos;
        }
    }

    return -1;
}

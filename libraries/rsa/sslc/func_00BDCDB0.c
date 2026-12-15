// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDCDB0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_find_by_subject: the first certificate in a stack with this subject.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDCDB0.c. */

#include "http/ssl_records.h"

extern X509_NAME *X509_get_subject_name(X509 *a);

extern int X509_NAME_cmp(X509_NAME *a, X509_NAME *b);

// src: PES6 src/overlays/https/func_00BDCDB0.c func_00BDCDB0
X509 *X509_find_by_subject(STACK *sk, X509_NAME *name) {
    X509 *x509;
    int i;
    for (i = 0; i < sk->num; i++) {
        x509 = (X509 *)sk->data[i];
        if (X509_NAME_cmp(X509_get_subject_name(x509), name) == 0) {
            return x509;
        }
    }

    return (void *)0;
}

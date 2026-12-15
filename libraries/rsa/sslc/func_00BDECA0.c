// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDECA0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_EXTENSION_set_data: copies the value into the extension.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDECA0.c. */

#include "http/ssleay_091b_types.h"

extern int ASN1_STRING_set(ASN1_STRING *str, unsigned char *data, int len);

// src: PES6 src/overlays/https/func_00BDECA0.c func_00BDECA0
int X509_EXTENSION_set_data(X509_EXTENSION *ex, ASN1_STRING *data) {
    int i;
    if (ex == 0) {
        return 0;
    }
    i = ASN1_STRING_set((ASN1_STRING *)ex->value, data->data, data->length);
    if (!i) {
        return 0;
    }
    return 1;
}

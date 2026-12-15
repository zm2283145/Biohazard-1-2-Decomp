// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDD660.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_STORE_get_by_subject: finds a certificate or revocation list by subject in the store's cache, then through
   its lookups, and adds a reference.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDD660.c. */

#include "http/ssl_records.h"

extern int X509_LOOKUP_by_subject(X509_LOOKUP *ctx, int type, X509_NAME *name, X509_OBJECT *ret);

extern void X509_OBJECT_up_ref_count(X509_OBJECT *a);

extern X509_OBJECT *X509_OBJECT_retrieve_by_subject(LHASH *h, int type, X509_NAME *name);

// src: PES6 src/overlays/https/func_00BDD660.c func_00BDD660
int X509_STORE_get_by_subject(X509_STORE_CTX *vs, int type, X509_NAME *name, X509_OBJECT *ret) {
    X509_STORE *ctx = vs->ctx;
    X509_LOOKUP *lu;
    X509_OBJECT stmp;
    X509_OBJECT *tmp;
    int i;
    int j;
    tmp = X509_OBJECT_retrieve_by_subject(ctx->certs, type, name);
    if (tmp == 0) {
        for (i = vs->current_method; i < ctx->get_cert_methods->num; i++) {
            lu = (X509_LOOKUP *)ctx->get_cert_methods->data[i];
            j = X509_LOOKUP_by_subject(lu, type, name, &stmp);
            if (j < 0) {
                vs->current_method = j;
                return j;
            } else if (j) {
                tmp = &stmp;
                break;
            }
        }

        vs->current_method = 0;
        if (tmp == 0) {
            return 0;
        }
    }
    ret->type = tmp->type;
    ret->data.ptr = tmp->data.ptr;
    X509_OBJECT_up_ref_count(ret);
    return 1;
}

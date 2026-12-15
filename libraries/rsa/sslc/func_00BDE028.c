// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDE028.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_STORE_set_default_paths: adds the file and directory lookups with SSLeay's default locations.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDE028.c. */

#include "http/ssl_records.h"

extern void ERR_clear_error(void);

extern X509_LOOKUP *X509_STORE_add_lookup(X509_STORE *v, X509_LOOKUP_METHOD *m);

extern X509_LOOKUP_METHOD *X509_LOOKUP_hash_dir(void);

extern X509_LOOKUP_METHOD *X509_LOOKUP_file(void);

extern int X509_LOOKUP_ctrl(X509_LOOKUP *ctx, int cmd, char *argc, long argl, char **ret);

// src: PES6 src/overlays/https/func_00BDE028.c func_00BDE028
int X509_STORE_set_default_paths(X509_STORE *ctx) {
    X509_LOOKUP *lookup;
    lookup = X509_STORE_add_lookup(ctx, X509_LOOKUP_file());
    if (lookup == 0) {
        return 0;
    }
    X509_LOOKUP_ctrl(lookup, 1, (void *)0, (long)3, (void *)0);
    lookup = X509_STORE_add_lookup(ctx, X509_LOOKUP_hash_dir());
    if (lookup == 0) {
        return 0;
    }
    X509_LOOKUP_ctrl(lookup, 2, (void *)0, (long)3, (void *)0);
    ERR_clear_error();
    return 1;
}

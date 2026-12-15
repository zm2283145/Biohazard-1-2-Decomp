// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAAF10.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   by_file_ctrl: the file lookup's control call; loads a certificate file, with X509_FILETYPE_DEFAULT taking SSLeay's
   default file and its environment override.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAAF10.c. */

#include "nethttp/sslc/err.h"

extern char *getenv(const char *__string);

typedef struct x509_lookup_st X509_LOOKUP;

extern char *X509_get_default_cert_file(void);

extern char *X509_get_default_cert_file_env(void);

extern int X509_load_cert_file(X509_LOOKUP *ctx, char *file, int type);

// src: PES6 src/overlays/https/func_00BAAF10.c func_00BAAF10
int by_file_ctrl(X509_LOOKUP *ctx, int cmd, char *argp, long argl, char **ret) {
    int ok = 0;
    char *file;
    switch (cmd) {
    case 1:
        if (argl == 3) {
            ok = X509_load_cert_file(ctx, X509_get_default_cert_file(), 1);
            if (!ok) {
                ERR_put_error(11, 214, 157, 0, 0);
            } else {
                file = (char *)getenv(X509_get_default_cert_file_env());
                ok = X509_load_cert_file(ctx, file, 1);
            }
        } else {
            ok = X509_load_cert_file(ctx, argp, (int)argl);
        }
        break;
    }

    return ok != 0;
}

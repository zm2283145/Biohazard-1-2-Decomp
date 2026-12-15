// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDE270.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_get_pubkey_parameters: fills in missing key parameters from the first key in the chain that has them.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDE270.c. */

#include "nethttp/sslc/err.h"

typedef struct stack_st {
    int num;
    char **data;
    unsigned char reserved_08[12];
} STACK;

typedef struct evp_pkey_st EVP_PKEY;

extern int EVP_PKEY_copy_parameters(EVP_PKEY *to, EVP_PKEY *from);

extern int EVP_PKEY_missing_parameters(EVP_PKEY *pkey);

typedef struct x509_st X509;

extern EVP_PKEY *X509_get_pubkey(X509 *x);

// src: PES6 src/overlays/https/func_00BDE270.c func_00BDE270
int X509_get_pubkey_parameters(EVP_PKEY *pkey, STACK *chain) {
    EVP_PKEY *ktmp = (void *)0;
    EVP_PKEY *ktmp2;
    int i;
    int j;
    if ((pkey != ((void *)0)) && (!EVP_PKEY_missing_parameters(pkey))) {
        return 1;
    }
    for (i = 0; i < chain->num; i++) {
        ktmp = X509_get_pubkey((X509 *)chain->data[i]);
        if (ktmp == ((void *)0)) {
            ERR_put_error(11, 223, 162, (void *)0, 0);
            return 0;
        }
        if (!EVP_PKEY_missing_parameters(ktmp)) {
            break;
        } else {
            ktmp = (void *)0;
        }
    }

    if (ktmp == ((void *)0)) {
        ERR_put_error(11, 223, 161, (void *)0, 0);
        return 0;
    }
    for (j = i - 1; j >= 0; j--) {
        ktmp2 = X509_get_pubkey((X509 *)chain->data[j]);
        EVP_PKEY_copy_parameters(ktmp2, ktmp);
    }

    if (pkey != ((void *)0)) {
        EVP_PKEY_copy_parameters(pkey, ktmp);
    }
    return 1;
}

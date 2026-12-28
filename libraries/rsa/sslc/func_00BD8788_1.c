// cc: ee-gcc2.9-991111+as210 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > func_00BD8788_1.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_STORE_CTX_get_ex_new_index: registers an extra-data index for certificate store contexts.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD8788.c. */

#include "nethttp/sslc/stack.h"

extern int CRYPTO_get_ex_new_index(int idx, STACK **sk, long argl, char *argp, int (*new_func)(), int (*dup_func)(),
                                   void (*free_func)());

extern int D_00719ABC;

extern STACK *D_00719AB8[];

// src: PES6 src/overlays/https/func_00BD8788.c func_00BD8788
int X509_STORE_CTX_get_ex_new_index(long argl, char *argp, int (*new_func)(), int (*dup_func)(), void (*free_func)()) {
    D_00719ABC++;
    return CRYPTO_get_ex_new_index(D_00719ABC - 1, D_00719AB8, argl, argp, new_func, dup_func, free_func);
}

STACK *D_00719AB8[2] = {
    0, 0,
};

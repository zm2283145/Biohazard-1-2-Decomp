// cc: ee-gcc2.9-991111+as210 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > func_00BD8788.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSL_SESSION_get_ex_new_index: registers an extra-data index for sessions.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD8788.c. */

#include "nethttp/sslc/stack.h"

extern int CRYPTO_get_ex_new_index(int idx, STACK **sk, long argl, char *argp, int (*new_func)(), int (*dup_func)(),
                                   void (*free_func)());


extern STACK *D_0071994C;

int D_00719948 = 0;

// src: PES6 src/overlays/https/func_00BD8788.c func_00BD8788
int SSL_SESSION_get_ex_new_index(long argl, char *argp, int (*new_func)(), int (*dup_func)(), void (*free_func)()) {
    D_00719948++;
    return CRYPTO_get_ex_new_index(D_00719948 - 1, &D_0071994C, argl, argp, new_func, dup_func, free_func);
}

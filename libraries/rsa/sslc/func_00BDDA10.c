// cc: ee-gcc2.9-991111 -Os -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDDA10.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_STORE_CTX_cleanup_ex_data: frees the registered extra-data functions of store contexts.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDDA10.c. */

#include "http/types_5.h"

extern void sk_pop_free(void *, void (*)(void *));

extern void *D_00719AB8;

extern s32 D_00719ABC[];

extern void CRYPTO_EX_DATA_FUNCS_free(void *);

// src: PES6 src/overlays/https/func_00BDDA10.c func_00BDDA10
s32 X509_STORE_CTX_cleanup_ex_data(void) {
    if (D_00719AB8 != 0) {
        sk_pop_free(D_00719AB8, &CRYPTO_EX_DATA_FUNCS_free);
        D_00719AB8 = 0;
        D_00719ABC[0] = 0;
    }
    return 1;
}

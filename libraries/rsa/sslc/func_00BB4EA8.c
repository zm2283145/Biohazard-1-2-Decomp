// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB4EA8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   CRYPTO_get_ex_data: one slot of an object's extra data, or null.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB4EA8.c. */

#include "http/ssleay_091b_types.h"

// src: PES6 src/overlays/https/func_00BB4EA8.c func_00BB4EA8
char *CRYPTO_get_ex_data(CRYPTO_EX_DATA *ad, int idx) {
    if (ad->sk == 0) {
        return 0;
    } else if (idx >= ad->sk->num) {
        return 0;
    } else {
        return ad->sk->data[idx];
    }
}

// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB4FC0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   CRYPTO_free_ex_data: runs the registered free functions and releases the slots.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB4FC0.c. */

#include "http/ssleay_091b_types.h"

extern void sk_free(STACK *);

extern char *CRYPTO_get_ex_data(CRYPTO_EX_DATA *ad, int idx);

// src: PES6 src/overlays/https/func_00BB4FC0.c func_00BB4FC0
void CRYPTO_free_ex_data(STACK *meth, char *obj, CRYPTO_EX_DATA *ad) {
    CRYPTO_EX_DATA_FUNCS *m;
    char *ptr;
    int i;
    int max;
    if (meth != 0) {
        max = meth->num;
        for (i = 0; i < max; i++) {
            m = (CRYPTO_EX_DATA_FUNCS *)meth->data[i];
            if ((m != 0) && (m->free_func != 0)) {
                ptr = CRYPTO_get_ex_data(ad, i);
                m->free_func(obj, ptr, ad, i, m->argl, m->argp);
            }
        }
    }
    if (ad->sk != 0) {
        sk_free(ad->sk);
        ad->sk = (void *)0;
    }
}

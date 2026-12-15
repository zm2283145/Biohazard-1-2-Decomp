// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB5098.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   CRYPTO_new_ex_data: starts an object's extra data and runs the registered constructors.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB5098.c. */

#include "http/ssleay_091b_types.h"

extern char *CRYPTO_get_ex_data(CRYPTO_EX_DATA *ad, int idx);

// src: PES6 src/overlays/https/func_00BB5098.c func_00BB5098
void CRYPTO_new_ex_data(STACK *meth, char *obj, CRYPTO_EX_DATA *ad) {
    CRYPTO_EX_DATA_FUNCS *m;
    char *ptr;
    int i;
    int max;
    ad->sk = (void *)0;
    if (meth != 0) {
        max = meth->num;
        for (i = 0; i < max; i++) {
            m = (CRYPTO_EX_DATA_FUNCS *)meth->data[i];
            if ((m != 0) && (m->new_func != 0)) {
                ptr = CRYPTO_get_ex_data(ad, i);
                m->new_func(obj, ptr, ad, i, m->argl, m->argp);
            }
        }
    }
}

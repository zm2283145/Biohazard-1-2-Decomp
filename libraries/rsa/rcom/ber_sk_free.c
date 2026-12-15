// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > ber_sk_free.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (ber_sk_free.c).
   BER_ITEMS_SK_free: frees a vector of BER items, and the contents it owns. */

#include <string.h>
#include "rcom/bsafe.h"
#include "nethttp/rcom-1.1.0/ber_item.h"
#include "rcom/r_com.h"

// src: OPENBN ref/rcom-1.1.0/ber_sk_free.c BER_ITEMS_SK_free
#line 13

void BER_ITEMS_SK_free(BER_ITEMS_SK *sk) {
    unsigned int i;

    for (i = 0; i < sk->capacity; i++) {
        if (sk->arr[i].data != 0) {
            if (sk->arr[i].state & 0x1) {
                R_free(sk->arr[i].data);
                sk->arr[i].data = 0;
            }
        }
    }

    if (sk->flag & 0x2) {
        if (sk->arr != 0) {
            R_free(sk->arr);
            sk->arr = 0;
        }
    }
    sk->count = 0;
    if (sk->flag & 0x1) {
        R_free(sk);
    }
}

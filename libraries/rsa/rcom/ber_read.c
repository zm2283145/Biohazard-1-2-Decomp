// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > ber_read.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (ber_read.c).
   BER_ITEMS_SK_init: sets up a vector of BER items over a caller's array, or one it will allocate. */

#include <string.h>
#include "rcom/bsafe.h"
#include "rcom/ber_item_2.h"

/* BER_ITEMS_SK_*: a vector of BER_ITEM structures (not of pointers, as the STACK of SSL-C). */
// src: OPENBN ref/rcom-1.1.0/ber_read.c BER_ITEMS_SK_init
void BER_ITEMS_SK_init(BER_ITEMS_SK *sk, BER_ITEM *arr, unsigned int count, unsigned int capacity) {
    sk->count = count;
    sk->capacity = capacity;
    if (arr == 0) {
        sk->flag = 2;
    } else {
        sk->flag = 0;
    }
    sk->arr = arr;
}

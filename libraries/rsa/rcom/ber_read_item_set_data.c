// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > ber_read_item_set_data.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (ber_read.c).
   BER_ITEM_set_data and BER_ITEMS_SK_get: point an item at new contents, and append an empty item to a vector. */

#include <string.h>
#include "rcom/bsafe.h"
#include "nethttp/rcom-1.1.0/ber_item.h"

// src: OPENBN ref/rcom-1.1.0/ber_read.c BER_ITEM_set_data
void BER_ITEM_set_data(BER_ITEM *item, void *data, unsigned int len) {
    item->state = (item->state & 0xff) | 0x8;
    item->data = data;
    item->len = len;
}

// src: OPENBN ref/rcom-1.1.0/ber_read.c BER_ITEMS_SK_get
int BER_ITEMS_SK_get(BER_ITEMS_SK *sk, int *outIndex) {
    int status;
    BER_ITEM *newItem;

    if (sk->count >= sk->capacity) {
        status = BER_ITEMS_SK_grow(sk, (sk->count + 2) * 2);
        if (status != 0) {
            return status;
        }
    }

    *outIndex = sk->count;
    newItem = sk->arr + sk->count++;
    memset(newItem, 0, sizeof(BER_ITEM));
    return 0;
}

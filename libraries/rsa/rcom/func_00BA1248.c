// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > func_00BA1248.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C: BER_ITEMS_append.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA1248.c. */

#include "http/m2c.h"
#include "nethttp/sslc/ber.h"

// src: PES6 src/overlays/https/func_00BA1248.c func_00BA1248
void BER_ITEMS_append(SslcBerItem *item, SslcBerItem *sub) {
    SslcBerItem *parent;

    parent = item->parent;
    sub->parent = parent;
    if (parent != NULL) {
        parent->flags = (u8)(parent->flags | 8);
    }
    sub->next = item->next;
    item->next = sub;
}

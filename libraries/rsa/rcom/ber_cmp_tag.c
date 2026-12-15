// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > ber_cmp_tag.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (ber_cmp_tag.c). BER_ITEM_cmp_tag: checks the tag, the
   class and the constructed bit of a BER item (7 on a mismatch). */

#include "rcom/bsafe.h"
#include "nethttp/rcom-1.1.0/ber_item.h"

// src: OPENBN ref/rcom-1.1.0/ber_cmp_tag.c BER_ITEM_cmp_tag
int BER_ITEM_cmp_tag(BER_ITEM *item, int wantedTag) {
    int constructedExpected;
    int constructedActual;

    if (item->tag != wantedTag) {
        return 7;
    }
    if (item->flags & 0xc0) {
        return 7;
    }
    constructedExpected = (item->tag == 16 || item->tag == 17) ? 1 : 0;
    constructedActual = ((item->flags & 0x20) != 0);
    return (constructedExpected != constructedActual) ? 7 : 0;
}

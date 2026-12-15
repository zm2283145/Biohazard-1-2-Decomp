// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > ber_item.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (ber_item.c).
   ber_header_len: the number of identifier and length bytes a BER item's header takes. */

#include <string.h>
#include "rcom/bsafe.h"
#include "nethttp/rcom-1.1.0/ber_item.h"

int ber_header_len(BER_ITEM *item);

/* The length of the header of an item: the tag octets (1 to 4) and the length octets (1 for the
 * indefinite length, otherwise short or long form). */
// src: OPENBN ref/rcom-1.1.0/ber_item.c ber_len_of_len
int ber_header_len(BER_ITEM *item) {
    int n;
    unsigned int tag;
    unsigned int len;

    tag = item->tag;
    if (tag < 31) {
        n = 1;
    } else if (tag < 128) {
        n = 2;
    } else if (tag < 16384) {
        n = 3;
    } else {
        n = 4;
    }

    len = item->len;
    if (item->flags & 2) {
        n += 1;
    } else if (len < 128) {
        n += 1;
    } else if (len < 256) {
        n += 2;
    } else if (len <= 0xffff) {
        n += 3;
    } else if (len <= 0xffffff) {
        n += 4;
    } else {
        n += 5;
    }
    return n;
}

// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > ber_read_item.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (ber_read.c).
   BER_read_item: decodes one item's tag and length from a buffer. */

#include <string.h>
#include "rcom/bsafe.h"
#include "nethttp/rcom-1.1.0/ber_item.h"

/* Decodes the BER header (identifier and length) in buf into the fields of the item and returns 0.
 * 2: the buffer is too short; 1: a tag of more than 32 bits; 3: a long-form length of more than 4
 * bytes. A multi-byte tag goes on while bit 0x80 is clear, the opposite of BER. */
/* @bug: a multi-byte tag ends at the first byte with bit 0x80 set, the opposite of BER's continuation bit. */
// src: OPENBN ref/rcom-1.1.0/ber_read.c BER_read_item
int BER_read_item(BER_ITEM *item, unsigned char *buf, unsigned long len) {
    unsigned int pos;
    unsigned int tag;
    unsigned int n;
    unsigned int tagByte;
    unsigned int idByte;
    unsigned long contentLen; /* match: 64-bit content lengths of up to eight bytes */

    pos = 0;
    if (len < 2) {
        return 2;
    }

    idByte = buf[pos++];
    item->flags = idByte & 0xe0;
    tag = idByte & 0x1f;
    if (tag == 31) {
        n = 0;
        tag = 0;
        if (pos >= len) {
            return 2;
        }
        for (;;) {
            tagByte = buf[pos++];
            tag = tag | (tagByte & 0x7f);
            if (tagByte & 0x80) {
                break;
            }
            n += 7;
            if (n > 32) {
                return 1;
            }
            tag = tag << 7;
            if (pos >= len) {
                return 2;
            }
        }
    }
    item->tag = tag;

    if (pos >= len) {
        return 2;
    }
    contentLen = buf[pos++];
    if (contentLen & 0x80) {
        contentLen = contentLen & 0x7f;
        if (contentLen == 0) {
            item->flags = item->flags | 2;
            item->state = item->state | 8;
        } else {
            if (contentLen > 8) {
                return 3;
            }
            if (pos + contentLen >= len) {
                return 2;
            }
            n = contentLen;
            contentLen = buf[pos++];
            while (--n != 0) {
                contentLen = (contentLen << 8) | buf[pos++];
            }
        }
    }

    item->len = contentLen;
    item->data = buf + pos;
    item->lenOfLen = pos;
    return 0;
}

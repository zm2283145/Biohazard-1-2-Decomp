// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > func_00BA1638.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C: BER_ITEM_set_header.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA1638.c. */

#include "http/types_5.h"

typedef struct {
    u8 reserved00[0x10];
    int tag;
    u8 tagClass;
    u8 reserved15[0x1];
    u8 flags;
} Asn1Tag;

// src: PES6 src/overlays/https/func_00BA1638.c func_00BA1638
void BER_ITEM_set_header(Asn1Tag *record, int tagClass, int tag, int flags) {
    u8 tagBits = ((u8)(tagClass & 0xc0U)) | (((u8)flags) & 0x2f);
    record->tagClass = tagBits;
    record->flags = record->flags | 8;
    if (((tagClass & 0xc0U) == 0) && ((tag - 0x10U) < 2)) {
        record->tagClass = tagBits | 0x20;
    }
    record->tag = tag;
}

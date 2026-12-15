// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BE8DA8_f2.c */
/* insdnas: copies a BER element's unsigned INTEGER to the end of a fixed buffer, padding it with zeros on the left.
   File 2's insdnas copy of netdnas's code. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_006B88E0(const BER_ELEMENT *item, ITEM *out); /* BERDecodeUnsignedIntPointer, held by netdnas's copy */

/* likely: BERDecodeUnsignedInt (high; the same C as netdnas's BERDecodeUnsignedInt builds these bytes; that copy
   has the name) */
// src: PES6 src/overlays/https/func_00BE8DA8.c func_00BE8DA8
s32 func_006B8868(const BER_ELEMENT *item, ITEM *out) {
    ITEM bytes;
    u32 padding;
    s32 status = func_006B88E0(item, &bytes);

    if (status) {
        return status;
    }
    if (bytes.len > out->len) {
        return BER_ERR_INPUT_DATA;
    }
    padding = out->len - bytes.len;
    T_memset(out->data, 0, padding);
    T_memcpy(out->data + padding, bytes.data, bytes.len);
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BE8780.c */
/* netdnas: reads a BIT STRING from a BER element: the first byte counts the unused bits of the last one. */

#include "rcom/netdnas_bsafe.h"

// src: PES6 src/overlays/https/func_00BE8780.c func_00BE8780
s32 BERDecodeBitString(const BER_ELEMENT *item, BerBitString *out) {
    if (item->content.data[0] >= 8) {
        return BER_ERR_INPUT_DATA;
    }
    if (item->content.data[0] != 0 && item->content.len < 2) {
        return BER_ERR_INPUT_DATA;
    }
    if (item->content.len == 1) {
        out->data = 0;
        out->len = 0;
        out->unused = 0;
    } else {
        out->data = item->content.data + 1;
        out->len = item->content.len - 1;
        out->unused = item->content.data[0];
    }
    return 0;
}

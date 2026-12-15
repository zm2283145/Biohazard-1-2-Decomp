// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BBFCF0.c */
/* netdnas: frees an extra item: its data when it owns it, the item when it was allocated. */

#include "ssl/netdnas_sslc.h"

/* likely: R_EITEM_free (high; same instructions as nethttp's R_EITEM_free; name held: already a symbol of the game) */
// src: PES6 src/overlays/https/func_00BBFCF0.c func_00BBFCF0
void func_006EFCA8(SslcEitem *item) {
    if ((item->flags & 2) && item->data) {
        func_006F0A40(item->data);
    }
    if (item->flags & 1) {
        func_006F0A40(item);
    }
}

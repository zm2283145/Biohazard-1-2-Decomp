// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BBFBC8.c */
/* netdnas: copies an extra item, taking its own copy of the data when either side asks for it. */

#include "ssl/netdnas_sslc.h"

extern s32 func_006EFA70(SslcEitem *item, s32 key1, s32 key2, void *data, u32 length, u32 flags); /* R_EITEM_set */

/* likely: R_EITEM_copy (high; same instructions as nethttp's R_EITEM_copy; name held: already a symbol of the game) */
// src: PES6 src/overlays/https/func_00BBFBC8.c func_00BBFBC8
s32 func_006EFB80(SslcEitem *destination, const SslcEitem *source, u32 flags) {
    u32 copy = (source->flags & 2) || (flags & 2) ? 2 : 0;
    s32 status;

    status = func_006EFA70(destination, source->key1, source->key2, source->data, source->length, copy);
    destination->type = source->type;
    return status;
}

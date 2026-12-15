// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BB9180.c */
/* netdnas: serialises an operation context's BER items: returns the needed length, and writes the bytes when a
   buffer is given. */

#include "ssl/netdnas_sslc.h"

extern u64 func_006D21B8(void *items);                                             /* BER_ITEMS_recalc_length */
extern s32 func_006D17C0(void *items, void *output, u64 *written, u64 capacity);   /* BER_ITEMS_encode */

/* likely: OP_CTX_encode (high; same instructions as nethttp's OP_CTX_encode; name held: already a symbol of the
   game) */
// src: PES6 src/overlays/https/func_00BB9180.c func_00BB9180
s32 func_006E9170(void *context, void *output, u64 *written, u64 capacity) {
    SslcOpCtx *writer = context;
    u64 length = func_006D21B8(writer->unk10);

    if (written) {
        *written = length;
    }
    if (!output) {
        return 0;
    }
    return func_006D17C0(writer->unk10, output, written, capacity);
}

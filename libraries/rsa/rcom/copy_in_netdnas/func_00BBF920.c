// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BBF920.c */
/* netdnas: DER-encodes the public key held in an item list (PKCS #1). */

#include "ssl/netdnas_sslc.h"

/* the one-shot operations as these calls pass them; the context argument is 0 */
extern s32 func_006EA180(void *context, void *operation, void *items, void *output, u64 *written, u64 capacity);
extern void *func_006F71B8(void); /* OP_rsa_pkcs1_public_key_encode */

/* likely: PK_encode_rsa_public_key (high; byte-identical siblings in nethttp, told apart by their order and spacing,
   which are the same here; name held: already a symbol of the game) */
// src: PES6 src/overlays/https/func_00BBF920.c func_00BBF920
s32 func_006EF8D8(void *eitems, u8 *output, u64 *written, u64 capacity) {
    return func_006EA180(0, func_006F71B8(), eitems, output, written, capacity);
}

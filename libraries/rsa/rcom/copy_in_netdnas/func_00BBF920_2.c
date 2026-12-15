// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BBF920_2.c */
/* netdnas: decodes a DER private key (PKCS #1) into an item list. */

#include "ssl/netdnas_sslc.h"

/* the one-shot operations as these calls pass them; the context argument is 0 */
extern s32 func_006EA090(void *context, void *operation, void *items, const void *data, long length, u64 *consumed);
extern void *func_006F7198(void); /* OP_rsa_pkcs1_private_key_decode */

/* likely: PK_decode_rsa_private_key (high; byte-identical siblings in nethttp, told apart by their order and
   spacing, which are the same here; name held: already a symbol of the game) */
// src: PES6 src/overlays/https/func_00BBF920.c func_00BBF920
s32 func_006EF9A8(void *eitems, const u8 *data, long length, u64 *consumed) {
    return func_006EA090(0, func_006F7198(), eitems, data, length, consumed);
}

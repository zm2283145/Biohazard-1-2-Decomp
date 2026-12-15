// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_00BB1B18.c */
/* netdnas: sets one component of a Diffie-Hellman object in its item list. */

#include "ssl/netdnas_sslc.h"

extern s32 func_006EFE08(void *eitems, u32 group, s32 key, u32 type, void *value, u32 length,
                         u32 flags); /* R_EITEMS_add */

/* likely: DH_set (high; same instructions as nethttp's DH_set; name held: already a symbol of the game) */
// src: PES6 src/overlays/https/func_00BB1B18.c func_00BB1B18
s32 func_006E1FE0(SslcDh *dh, s32 key, void *value, u32 auxiliary) {
    return func_006EFE08(dh->unk04, 0x12, key, 2, value, auxiliary, 0x12);
}

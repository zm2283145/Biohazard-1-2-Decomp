// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BC6D90.c */
/* netdnas: decodes a DER RSA public key into the given object, or a new one. */

#include "ssl/netdnas_sslc.h"

extern s32 func_006EF940(void *eitems, const u8 *data, long length, u64 *consumed); /* PK_decode_rsa_public_key */
extern s32 func_006F01C8(void *eitems, s32 option);                                  /* R_EITEMS_compact */
extern SslcRsa *func_006F6780(void); /* RSA_new */

/* likely: d2i_RSAPublicKey (high; same instructions as nethttp's d2i_RSAPublicKey; name held: already a symbol of
   the game) */
// src: PES6 src/overlays/https/func_00BC6D90.c func_00BC6D90
SslcRsa *func_006F6D48(SslcRsa **owner, u8 **input, long length) {
    u64 consumed;
    SslcRsa *rsa = 0;

    if (owner) {
        rsa = *owner;
    }
    if (!rsa) {
        rsa = func_006F6780();
        if (!rsa) {
            goto done;
        }
    }
    if (func_006EF940(rsa->unk04, *input, length, &consumed) || func_006F01C8(rsa->unk04, 0)) {
        if (!owner || rsa != *owner) {
            func_006F66E8(rsa);
        }
        rsa = 0;
    }
done:
    if (owner && rsa) {
        *owner = rsa;
    }
    return rsa;
}

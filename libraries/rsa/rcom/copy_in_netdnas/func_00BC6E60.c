// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BC6E60.c */
/* netdnas: decodes a DER RSA private key into the given object, or a new one. */

#include "ssl/netdnas_sslc.h"

extern s32 func_006EF9A8(void *eitems, const u8 *data, long length, u64 *consumed); /* PK_decode_rsa_private_key */
extern s32 func_006F01C8(void *eitems, s32 option);                                  /* R_EITEMS_compact */
extern SslcRsa *func_006F6780(void); /* RSA_new */

/* likely: d2i_RSAPrivateKey (high; same instructions as nethttp's d2i_RSAPrivateKey; name held: already a symbol of
   the game) */
// src: PES6 src/overlays/https/func_00BC6E60.c func_00BC6E60
SslcRsa *func_006F6E18(SslcRsa **owner, u8 **input, long length) {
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
    if (func_006EF9A8(rsa->unk04, *input, length, &consumed) || func_006F01C8(rsa->unk04, 0)) {
        if (!owner || *owner != rsa) {
            func_006F66E8(rsa);
        }
        rsa = 0;
    }
done:
    if (rsa && owner) {
        *owner = rsa;
    }
    return rsa;
}

// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BE4118_1.c */
/* netdnas: the decrypting twin of AHChooseEncryptEncryptUpdate, with the same code. */

#include "rcom/netdnas_bsafe.h"

// src: PES6 src/overlays/https/func_00BE4118.c func_00BE4118
s32 AHChooseEncryptDecryptUpdate(AHChooseEncrypt *self, void *out, u32 *outLen, u32 maxOutLen, const void *in,
                                 u32 inLen, void *randomAlg, void *surrender) {
    s32 status = ((const A_PublicKeyAlga *)self->choice.methods)
                     ->Update(self->choice.context.data, out, outLen, maxOutLen, in, inLen, surrender);

    if (status) {
        return ConvertAlgaeError(status);
    }
    return status;
}

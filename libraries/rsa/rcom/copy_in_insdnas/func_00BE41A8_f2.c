// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BE41A8_f2.c */
/* insdnas: finishes the public-key cipher chosen at Init and translates its status. File 2's insdnas copy of
   netdnas's code. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_006B5A50(s32 status); /* ConvertAlgaeError, held by netdnas's copy */

/* likely: AHChooseEncryptEncryptFinal (high; the same C as netdnas's AHChooseEncryptEncryptFinal builds these
   bytes; that copy has the name) */
// src: PES6 src/overlays/https/func_00BE41A8.c func_00BE41A8
s32 func_006B3A38(AHChooseEncrypt *self, void *out, u32 *outLen, u32 maxOutLen, void *randomAlg, void *surrender) {
    s32 status = ((const A_PublicKeyAlga *)self->choice.methods)
                     ->Final(self->choice.context.data, out, outLen, maxOutLen, surrender);

    if (status) {
        return func_006B5A50(status);
    }
    return status;
}

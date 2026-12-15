// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BE4118_f2.c */
/* insdnas: feeds data to the public-key cipher chosen at Init and translates its status. File 2's insdnas copy of
   netdnas's code. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_006B5A50(s32 status); /* ConvertAlgaeError, held by netdnas's copy */

/* likely: AHChooseEncryptEncryptUpdate (high; the same C as netdnas's AHChooseEncryptEncryptUpdate builds these
   bytes; that copy has the name) */
// src: PES6 src/overlays/https/func_00BE4118.c func_00BE4118
s32 func_006B39A8(AHChooseEncrypt *self, void *out, u32 *outLen, u32 maxOutLen, const void *in, u32 inLen,
                  void *randomAlg, void *surrender) {
    s32 status = ((const A_PublicKeyAlga *)self->choice.methods)
                     ->Update(self->choice.context.data, out, outLen, maxOutLen, in, inLen, surrender);

    if (status) {
        return func_006B5A50(status);
    }
    return status;
}

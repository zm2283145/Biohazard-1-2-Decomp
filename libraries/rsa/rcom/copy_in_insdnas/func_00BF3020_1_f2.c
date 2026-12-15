// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BF3020_1_f2.c */
/* insdnas: checks the algorithm object and the random generator, then passes the data to the decrypting update. File
   2's insdnas copy of netdnas's code. */

#include "rcom/netdnas_bsafe.h"

/* likely: B_DecryptUpdate (high; the same C as netdnas's B_DecryptUpdate builds these bytes; that copy has the
   name) */
// src: PES6 src/overlays/https/func_00BF3020.c func_00BF3020
s32 func_006C2D08(BsafeAlgorithmObj *obj, u8 *output, u32 *outLen, u32 maxOutLen, const u8 *input, u32 inputLen,
                  BsafeAlgorithmObj *randomAlg, void *surrender) {
    s32 status = AlgorithmWrapCheck(obj);

    if (status == 0) {
        status = RandomAlgorithmCheck(randomAlg);
        if (status) {
            return status;
        }
        return B_AlgorithmDecryptUpdate(obj, output, outLen, maxOutLen, input, inputLen, randomAlg, surrender);
    }
    return status;
}

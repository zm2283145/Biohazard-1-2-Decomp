// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BF3020_1.c */
/* netdnas: checks the algorithm object and the random generator, then passes the data to the decrypting update. */

#include "rcom/netdnas_bsafe.h"

// src: PES6 src/overlays/https/func_00BF3020.c func_00BF3020
s32 B_DecryptUpdate(BsafeAlgorithmObj *obj, u8 *output, u32 *outLen, u32 maxOutLen, const u8 *input, u32 inputLen,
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

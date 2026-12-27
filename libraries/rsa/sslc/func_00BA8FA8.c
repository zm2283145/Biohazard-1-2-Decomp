// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > func_00BA8FA8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BN_default_init: initialises the big number library once, guarded by a flag it clears.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA8FA8.c. */

#include "http/m2c.h"

M2C_UNK BN_library_init(M2C_UNK *);


extern char D_0071B500[];

s32 D_007153D0 __attribute__((aligned(8))) = 1;

// src: PES6 src/overlays/https/func_00BA8FA8.c func_00BA8FA8
s32 BN_default_init(void) {
    if (D_007153D0 != 0) {
        D_007153D0 = 0;
        BN_library_init(((void *)D_0071B500));
    }
    return 0;
}

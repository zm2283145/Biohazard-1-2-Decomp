// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BD7168_1.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   SIO_sock_should_retry: for a result of 0 or -1, whether the socket error is a temporary condition.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD7168.c. */

#include "http/types_5.h"

s32 *__sceNetGlueErrnoLoc(s32);

s32 SIO_sock_non_fatal_error(s32);

// src: PES6 src/overlays/https/func_00BD7168.c func_00BD7168
s32 SIO_sock_should_retry(s32 result) {
    s32 failed;

    failed = (u32)(result + 1) < 2U;
    if (failed != 0) {
        return SIO_sock_non_fatal_error(*__sceNetGlueErrnoLoc(failed));
    }
    return 0;
}

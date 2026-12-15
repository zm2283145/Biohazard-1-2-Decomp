// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCD070.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: ssl3_part_read.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCD070.c. */

#include "http/m2c.h"
#include "nethttp/sslc/ssl_obj.h"

// src: PES6 src/overlays/https/func_00BCD070.c func_00BCD070
s32 ssl3_part_read(void *ssl, s32 count) {
    ((SslcConn *)ssl)->rwstate = 3;
    if (count < 0) {
        return count;
    }
    ((SslcConn *)ssl)->init_num = (s32)(((SslcConn *)ssl)->init_num + count);
    return 0;
}

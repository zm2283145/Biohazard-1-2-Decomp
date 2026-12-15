// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB24B8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: DSA_set_default_method_size_cb.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB24B8.c. */

#include "http/m2c.h"
#include "nethttp/sslc/common_global.h"

// src: PES6 src/overlays/https/func_00BB24B8.c func_00BB24B8
void DSA_set_default_method_size_cb(s32 callback) {
    get_common_global()->dsa_size = (int (*)())callback;
}

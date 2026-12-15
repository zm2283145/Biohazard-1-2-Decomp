// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > func_00BB8D78_1.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   OP_CTX_init_read: initialises a coder context with the decoding operations only (OP_read_funcs).
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB8D78.c. */

#include "http/types_5.h"

extern void OP_CTX_init_meth(s32, s32);

extern s32 OP_read_funcs(void);

// src: PES6 src/overlays/https/func_00BB8D78.c func_00BB8D78
void OP_CTX_init_read(s32 context) {
    OP_CTX_init_meth(context, OP_read_funcs());
}

// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > func_00BBA0A0.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   OP_decode: decodes a buffer in one call with the caller's context or a temporary one: item codes, then the input,
   then the run.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA0A0.c. */

#include "http/types_5.h"

typedef s32 (*OperationCallback)(void *, void *, u64 *, s32, void *, s32);

extern s32 OP_default_callback(void *, void *, u64 *, s32, void *, s32);

extern void OP_CTX_init_read(void *), OP_CTX_reset(void *), OP_CTX_free(void *);

extern void OP_CTX_set_function(void *, OperationCallback);

extern s32 OP_CTX_code(void *, void *), OP_CTX_run(void *, void *), OP_CTX_decode(void *, void *, s32, s32);

// src: PES6 src/overlays/https/func_00BBA0A0.c func_00BBA0A0
s32 OP_decode(u8 *supplied, void *options, void *operation, void *buffer, s32 length, s32 mode) {
    s32 result;
    u8 *context;
    u8 local[240];
    if (supplied == 0) {
        OP_CTX_init_read(local);
        OP_CTX_set_function(local, OP_default_callback);
        context = local;
    } else {
        OP_CTX_reset(supplied);
        context = supplied;
    }
    if (((options == 0) || ((result = OP_CTX_code(context, options), result == 0))) &&
        ((result = OP_CTX_decode(context, buffer, length, mode), result == 0))) {
        result = OP_CTX_run(context, operation);
    }
    if (supplied == 0) {
        OP_CTX_free(local);
    }
    return result;
}

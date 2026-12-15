// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > func_00BBA190.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   OP_encode: encodes in one call with the caller's context or a temporary one: item codes, the run, then the output.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA190.c. */

#include "http/types_5.h"

typedef s32 (*OperationCallback)(void *, void *, u64 *, s32, void *, s32);

extern s32 OP_default_callback(void *, void *, u64 *, s32, void *, s32);

extern void OP_CTX_set_function(void *, OperationCallback);

extern s32 OP_CTX_code(void *, void *), OP_CTX_run(void *, void *), OP_CTX_encode(void *, void *, s32 *, s32);

// src: PES6 src/overlays/https/func_00BBA190.c func_00BBA190
s32 OP_encode(u8 *supplied, void *options, void *operation, void *buffer, s32 *length, s32 mode) {
    int result;
    u8 *context;
    u8 local[240];
    if (supplied == 0) {
        OP_CTX_init(local);
        OP_CTX_set_function(local, OP_default_callback);
        context = local;
    } else {
        OP_CTX_reset(supplied);
        context = supplied;
    }
    if (((options == 0) || ((result = OP_CTX_code(context, options), result == 0))) &&
        ((result = OP_CTX_run(context, operation), result == 0))) {
        result = OP_CTX_encode(context, buffer, length, mode);
    }
    if (supplied == 0) {
        OP_CTX_free(local);
    }
    return result;
}

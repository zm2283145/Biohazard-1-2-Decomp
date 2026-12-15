// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 ONLY | libraries > unidentified > copy in netdnas > func_00BBA190_f1.c */
/* netdnas: one-shot use of a processing context, the other way round from func_006EA090: prepares the caller's context,
   or a temporary 240-byte one on the stack, applies the options, runs the operation (func_006E9F40) and then takes the
   result into the buffer (func_006E9170). Part of the overlay's SSL library.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA190.c. */
#include "ssl/netdnas_sslc.h"

extern s32 D_006E8B78(void *, void *, u64 *, s32, void *, s32); /* the callback a temporary context is given */
extern void func_006E8D68(void *context);
extern void func_006E8DC8(void *context, OperationCallback callback);
extern s32 func_006E8DD8(void *context, void *options);
extern void func_006E9088(void *context);
extern void func_006E9110(void *context);
extern s32 func_006E9170(void *context, void *buffer, s32 *length, s32 mode);
extern s32 func_006E9F40(void *context, void *operation);

// src: PES6 src/overlays/https/func_00BBA190.c func_00BBA190
s32 func_006EA180(u8 *supplied, void *options, void *operation, void *buffer, s32 *length, s32 mode) {
    s32 result;
    u8 *context;
    u8 local[240];
    if (supplied == 0) {
        func_006E8D68(local);
        func_006E8DC8(local, D_006E8B78);
        context = local;
    } else {
        func_006E9110(supplied);
        context = supplied;
    }
    if (((options == 0) || ((result = func_006E8DD8(context, options)) == 0)) &&
        ((result = func_006E9F40(context, operation)) == 0)) {
        result = func_006E9170(context, buffer, length, mode);
    }
    if (supplied == 0) {
        func_006E9088(local);
    }
    return result;
}

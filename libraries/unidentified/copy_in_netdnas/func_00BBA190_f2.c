// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > unidentified > copy in netdnas > func_00BBA190_f2.c */
/* netdnas (File 2): one-shot use of a processing context: prepares the caller's context, or a temporary 240-byte one on
   the stack, applies the options, runs the operation (func_006D9678) and then takes the result into the buffer
   (func_006D88A8). The same C as File 1's func_006EA180. Part of the overlay's SSL library.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA190.c. */
#include "ssl/netdnas_sslc.h"

extern s32 D_006D82B0(void *, void *, u64 *, s32, void *, s32); /* the callback a temporary context is given */
extern void func_006D84A0(void *context);
extern void func_006D8500(void *context, OperationCallback callback);
extern s32 func_006D8510(void *context, void *options);
extern void func_006D87C0(void *context);
extern void func_006D8848(void *context);
extern s32 func_006D88A8(void *context, void *buffer, s32 *length, s32 mode);
extern s32 func_006D9678(void *context, void *operation);

// src: PES6 src/overlays/https/func_00BBA190.c func_00BBA190
s32 func_006D98B8(u8 *supplied, void *options, void *operation, void *buffer, s32 *length, s32 mode) {
    s32 result;
    u8 *context;
    u8 local[240];
    if (supplied == 0) {
        func_006D84A0(local);
        func_006D8500(local, D_006D82B0);
        context = local;
    } else {
        func_006D8848(supplied);
        context = supplied;
    }
    if (((options == 0) || ((result = func_006D8510(context, options)) == 0)) &&
        ((result = func_006D9678(context, operation)) == 0)) {
        result = func_006D88A8(context, buffer, length, mode);
    }
    if (supplied == 0) {
        func_006D87C0(local);
    }
    return result;
}

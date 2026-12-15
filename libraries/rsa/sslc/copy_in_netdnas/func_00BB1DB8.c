// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_00BB1DB8.c */
/* netdnas: duplicates a Diffie-Hellman object's parameters, leaving out items 3 and 4. */

#include "ssl/netdnas_sslc.h"

extern SslcDh *func_006E1D98(void *method);                           /* DH_new_meth */
extern void *func_006EFBE8(void *to, void *from, u32 group);          /* R_EITEMS_dup */
extern s32 func_006EFFB0(void *eitems, u32 group, s32 key, s32 type); /* R_EITEMS_delete */

/* likely: DH_params_dup (high; same instructions as nethttp's DH_params_dup; name held: already a symbol of the
   game) */
// src: PES6 src/overlays/https/func_00BB1DB8.c func_00BB1DB8
SslcDh *func_006E2280(SslcDh *source) {
    SslcDh *copy = func_006E1D98(source->unk08);

    if (copy) {
        if (func_006EFBE8(copy->unk04, source->unk04, 0x12)) {
            func_006EFFB0(copy->unk04, 0x12, 3, 0);
            func_006EFFB0(copy->unk04, 0x12, 4, 0);
            return copy;
        }
        func_006E1EF0(copy);
    }
    return 0;
}

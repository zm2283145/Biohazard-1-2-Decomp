// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > rcom > func_00BC0EA0.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   R_rand_new: a copy of a random generator (null: the default one), with its state cloned through its control call. */

/* the shared headers below still use these donor placeholders */
#define func_00BC1088 R_rand_get_default
#include "http/byte_source.h"

extern void *R_malloc(u32 size);

extern void R_free(void *block);

extern void *memset(void *dest, int value, u32 size);

// src: PES6 src/overlays/https/func_00BC0EA0.c func_00BC0EA0
HttpsByteSource *R_rand_new(HttpsByteSource *source) {
    HttpsByteSource *copy;

    if (!source) {
        return R_rand_new(R_rand_get_default());
    }
    copy = R_malloc(sizeof(*copy));
    if (!copy) {
        return 0;
    }
    memset(copy, 0, sizeof(*copy));
    copy->flags |= 1;
    *copy = *source;
    copy->state = 0;
    copy->flags |= 1;
    if (source->control && source->control(source, 1, copy)) {
        R_free(copy);
        copy = 0;
    }
    return copy;
}

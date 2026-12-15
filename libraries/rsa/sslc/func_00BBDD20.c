// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BBDD20.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   PK_CTX_new: allocates a PK context with RCOM's default methods.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBDD20.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BBDD20 PK_CTX_new
#define func_00BC0A38 R_malloc
#include "http/types_5.h"
#include "http/key_object.h"

// src: PES6 src/overlays/https/func_00BBDD20.c func_00BBDD20
KeyObject *PK_CTX_new(void) {
    KeyObject *key = R_malloc(sizeof(KeyObject));
    KeyObject *result = 0;
    if (key) {
        key->flags = 1;
        key->methods = &D_00718548;
        key->parameters = 0;
        key->privateData = 0;
        result = key;
    }
    return result;
}

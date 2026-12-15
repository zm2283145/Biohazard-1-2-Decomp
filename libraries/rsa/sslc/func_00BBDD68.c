// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BBDD68.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   PK_CTX_free: runs the methods' destructor, frees the parameter list and the context if it was allocated.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBDD68.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BBFDA0 R_EITEMS_free
#define func_00BC0A88 R_free
#include "http/types_5.h"
#include "http/key_object.h"

// src: PES6 src/overlays/https/func_00BBDD68.c func_00BBDD68
void PK_CTX_free(KeyObject *key) {
    const KeyMethods *methods = key->methods;
    if (methods) {
        methods->destroy(key);
    }
    if (key->parameters) {
        R_EITEMS_free(key->parameters);
    }
    if (key->flags & 1) {
        R_free(key);
    }
}

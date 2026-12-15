// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDE778.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509v3_get_ext_by_NID: the next extension of a type after lastpos; -2 for an unknown identifier.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDE778.c. */

#include "http/types_5.h"

s32 OBJ_nid2obj(s32);

s32 X509v3_get_ext_by_OBJ(s32, s32, s32);

// src: PES6 src/overlays/https/func_00BDE778.c func_00BDE778
s32 X509v3_get_ext_by_NID(s32 extensions, s32 nid, s32 lastPosition) {
    s32 object;

    object = OBJ_nid2obj(nid);
    if (object == 0) {
        return -2;
    }
    return X509v3_get_ext_by_OBJ(extensions, object, lastPosition);
}

// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDE778_1.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_NAME_get_index_by_NID: the next name entry of a type after lastpos; -2 for an unknown identifier.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDE778.c. */

#include "http/types_5.h"

s32 OBJ_nid2obj(s32);

s32 X509_NAME_get_index_by_OBJ(s32, s32, s32);

// src: PES6 src/overlays/https/func_00BDE778.c func_00BDE778
s32 X509_NAME_get_index_by_NID(s32 name, s32 nid, s32 lastPosition) {
    s32 object;

    object = OBJ_nid2obj(nid);
    if (object == 0) {
        return -2;
    }
    return X509_NAME_get_index_by_OBJ(name, object, lastPosition);
}

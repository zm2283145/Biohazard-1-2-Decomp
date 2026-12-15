// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDEA78.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_EXTENSION_create_by_NID: builds an extension for a numeric identifier.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDEA78.c. */

#include "http/m2c.h"

extern void ERR_put_error(s32, s32, s32, s32, s32);

M2C_UNK ASN1_OBJECT_free(s32);

s32 OBJ_nid2obj(s32);

s32 X509_EXTENSION_create_by_OBJ(s32, s32, s32, s32);

// src: PES6 src/overlays/https/func_00BDEA78.c func_00BDEA78
s32 X509_EXTENSION_create_by_NID(s32 extension, s32 nid, s32 critical, s32 data) {
    s32 result;
    s32 object;

    object = OBJ_nid2obj(nid);
    if (object == 0) {
        ERR_put_error(0xB, 0xDD, 0xA3, 0, 0);
        return 0;
    }
    result = X509_EXTENSION_create_by_OBJ(extension, object, critical, data);
    if (result == 0) {
        ASN1_OBJECT_free(object);
    }
    return result;
}

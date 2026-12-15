// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB8868.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   OBJ_create: registers a new object from its dotted identifier and names, under a new numeric identifier.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB8868.c. */

#include "http/m2c.h"

extern s32 a2d_ASN1_OBJECT(s32, s32, s32, s32);

extern void ERR_put_error(s32, s32, s32, s32, s32);

extern s32 OBJ_new_nid(s32);

M2C_UNK ASN1_OBJECT_free(s32);

s32 ASN1_OBJECT_create(s32, s32, s32, s32, s32);

s32 OBJ_add_object(s32);

s32 R_malloc(s32);

M2C_UNK R_free(s32);

// src: PES6 src/overlays/https/func_00BB8868.c func_00BB8868
s32 OBJ_create(s32 oid, s32 shortName, s32 longName) {
    s32 written;
    s32 length;
    s32 buffer;
    s32 object;
    s32 result;

    length = a2d_ASN1_OBJECT(0, 0, oid, -1);
    result = 0;
    if (length <= 0) {
        return 0;
    }
    buffer = R_malloc(length);
    if (buffer == 0) {
        ERR_put_error(8, 0x64, 0x64, 0, 0);
        return 0;
    }
    written = a2d_ASN1_OBJECT(buffer, length, oid, -1);
    object = ASN1_OBJECT_create(OBJ_new_nid(1), buffer, written, shortName, longName);
    if (object != 0) {
        result = OBJ_add_object(object);
    }
    ASN1_OBJECT_free(object);
    R_free(buffer);
    return result;
}

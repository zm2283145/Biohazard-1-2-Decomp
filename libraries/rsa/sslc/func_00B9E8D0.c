// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00B9E8D0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_OBJECT_new.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9E8D0.c. */

#include "http/m2c.h"
#include "nethttp/sslc/asn1.h"

extern void ERR_put_error(s32, s32, s32, s32, s32);

void *R_malloc(M2C_UNK);

// src: PES6 src/overlays/https/func_00B9E8D0.c func_00B9E8D0
void *ASN1_OBJECT_new(void) {
    ASN1_OBJECT *object;

    object = (ASN1_OBJECT *)R_malloc(0x18);
    if (object == NULL) {
        ERR_put_error(0xD, 0x71, 0x21, 0, 0);
        return NULL;
    }
    object->length = 0;
    object->flags = 1;
    object->data = 0;
    object->nid = 0;
    object->sn = 0;
    object->ln = 0;
    return object;
}

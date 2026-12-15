// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BB7F30.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   cleanup3: drops one reference to an added object (counted in its nid during OBJ_cleanup) and frees the table
   entry.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7F30.c. */

#include "nethttp/sslc/mem.h"
#include "nethttp/sslc/asn1.h"

extern void ASN1_OBJECT_free(ASN1_OBJECT *a);

typedef struct added_obj_st {
    int type;
    ASN1_OBJECT *obj;
} ADDED_OBJ;

// src: PES6 src/overlays/https/func_00BB7F30.c func_00BB7F30
void cleanup3(ADDED_OBJ *a) {
    if ((--a->obj->nid) == 0) {
        ASN1_OBJECT_free(a->obj);
    }
    R_free((char *)a);
}

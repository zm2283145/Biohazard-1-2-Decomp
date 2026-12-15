// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDED80.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509v3_pack_type_by_OBJ: the packing type registered for an extension object; 1 when unknown.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDED80.c. */

#include "http/ssleay_091b_types.h"

extern int OBJ_obj2nid(ASN1_OBJECT *o);

extern int X509v3_pack_type_by_NID(int nid);

// src: PES6 src/overlays/https/func_00BDED80.c func_00BDED80
int X509v3_pack_type_by_OBJ(ASN1_OBJECT *obj) {
    int nid;
    nid = OBJ_obj2nid(obj);
    if (nid == 0) {
        return 1;
    }
    return X509v3_pack_type_by_NID(nid);
}

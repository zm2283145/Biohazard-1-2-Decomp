// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00B9E9E0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_OBJECT_create.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9E9E0.c. */

#include "http/ssleay_091b_types.h"

extern ASN1_OBJECT *OBJ_dup(ASN1_OBJECT *o);

// src: PES6 src/overlays/https/func_00B9E9E0.c func_00B9E9E0
ASN1_OBJECT *ASN1_OBJECT_create(int nid, unsigned char *data, int len, char *sn, char *ln) {
    ASN1_OBJECT o;
    o.sn = sn;
    o.ln = ln;
    o.data = data;
    o.nid = nid;
    o.length = len;
    o.flags = (0x01 | 0x04) | 0x08;
    return OBJ_dup(&o);
}

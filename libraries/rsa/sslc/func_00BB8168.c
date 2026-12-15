// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB8168.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   OBJ_nid2obj: the object for a numeric identifier, from the built-in table or the added ones.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB8168.c. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/asn1.h"

typedef struct lhash_st LHASH;

extern char *lh_retrieve(LHASH *lh, char *data);

extern ASN1_OBJECT D_00717258[140];

typedef struct added_obj_st {
    int type;
    ASN1_OBJECT *obj;
} ADDED_OBJ;

extern LHASH *added;

// src: PES6 src/overlays/https/func_00BB8168.c func_00BB8168
ASN1_OBJECT *OBJ_nid2obj(int n) {
    ADDED_OBJ ad;
    ADDED_OBJ *adp;
    ASN1_OBJECT ob;
    if ((n >= 0) && (n < 140)) {
        if ((n != 0) && (D_00717258[n].nid == 0)) {
            ERR_put_error(8, 103, 101, 0, 0);
            return 0;
        }
        return (ASN1_OBJECT *)(&D_00717258[n]);
    } else if (added == 0) {
        return 0;
    } else {
        ad.type = 3;
        ad.obj = &ob;
        ob.nid = n;
        adp = (ADDED_OBJ *)lh_retrieve(added, (char *)(&ad));
        if (adp != 0) {
            return adp->obj;
        } else {
            ERR_put_error(8, 103, 101, 0, 0);
            return 0;
        }
    }
}

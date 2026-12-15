// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB84B0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   OBJ_sn2nid: the numeric identifier for a short name.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB84B0.c. */

#include "nethttp/sslc/asn1.h"

typedef struct lhash_st LHASH;

extern char *lh_retrieve(LHASH *lh, char *data);

extern ASN1_OBJECT *D_00717F78[100];

typedef struct added_obj_st {
    int type;
    ASN1_OBJECT *obj;
} ADDED_OBJ;

extern LHASH *added;

extern int sn_cmp(ASN1_OBJECT **ap, ASN1_OBJECT **bp);

// src: PES6 src/overlays/https/func_00BB84B0.c func_00BB84B0
int OBJ_sn2nid(char *s) {
    ASN1_OBJECT o;
    ASN1_OBJECT *oo = &o;
    ASN1_OBJECT **op;
    ADDED_OBJ ad;
    ADDED_OBJ *adp;
    o.sn = s;
    if (added != 0) {
        ad.type = 1;
        ad.obj = &o;
        adp = (ADDED_OBJ *)lh_retrieve(added, (char *)(&ad));
        if (adp != 0) {
            return adp->obj->nid;
        }
    }
    op = (ASN1_OBJECT **)OBJ_bsearch((char *)(&oo), (char *)D_00717F78, 100, sizeof(ASN1_OBJECT *), (int (*)())sn_cmp);
    if (op == 0) {
        return 0;
    }
    return (*op)->nid;
}

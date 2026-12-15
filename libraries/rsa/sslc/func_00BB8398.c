// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB8398.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   OBJ_obj2nid: the numeric identifier of an object, from the added objects or a binary search of the built-in ones.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB8398.c. */

typedef struct lhash_st LHASH;

extern char *lh_retrieve(LHASH *lh, char *data);

typedef struct asn1_object_st {
    unsigned char reserved_00[8];
    int nid;
    unsigned char reserved_0c[12];
} ASN1_OBJECT;

extern ASN1_OBJECT *D_00718308[101];

typedef struct added_obj_st {
    int type;
    ASN1_OBJECT *obj;
} ADDED_OBJ;

extern LHASH *added;

extern int obj_cmp(ASN1_OBJECT **ap, ASN1_OBJECT **bp);

// src: PES6 src/overlays/https/func_00BB8398.c func_00BB8398
int OBJ_obj2nid(ASN1_OBJECT *a) {
    ASN1_OBJECT **op;
    ADDED_OBJ ad;
    ADDED_OBJ *adp;
    if (a == 0) {
        return 0;
    }
    if (a->nid != 0) {
        return a->nid;
    }
    if (added != 0) {
        ad.type = 0;
        ad.obj = a;
        adp = (ADDED_OBJ *)lh_retrieve(added, (char *)(&ad));
        if (adp != 0) {
            return adp->obj->nid;
        }
    }
    op = (ASN1_OBJECT **)OBJ_bsearch((char *)(&a), (char *)D_00718308, 101, sizeof(ASN1_OBJECT *), (int (*)())obj_cmp);
    if (op == 0) {
        return 0;
    }
    return (*op)->nid;
}

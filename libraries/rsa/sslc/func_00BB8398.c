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

extern ASN1_OBJECT D_00717258[];

ASN1_OBJECT *D_00718308[101] = {
    &D_00717258[0], &D_00717258[11], &D_00717258[12], &D_00717258[81], &D_00717258[13],
    &D_00717258[100], &D_00717258[105], &D_00717258[14], &D_00717258[15], &D_00717258[16],
    &D_00717258[17], &D_00717258[18], &D_00717258[106], &D_00717258[107], &D_00717258[99],
    &D_00717258[101], &D_00717258[102], &D_00717258[82], &D_00717258[83], &D_00717258[84],
    &D_00717258[85], &D_00717258[86], &D_00717258[87], &D_00717258[88], &D_00717258[103],
    &D_00717258[89], &D_00717258[90], &D_00717258[126], &D_00717258[19], &D_00717258[96],
    &D_00717258[95], &D_00717258[124], &D_00717258[125], &D_00717258[104], &D_00717258[29],
    &D_00717258[31], &D_00717258[45], &D_00717258[30], &D_00717258[67], &D_00717258[66],
    &D_00717258[42], &D_00717258[32], &D_00717258[41], &D_00717258[64], &D_00717258[70],
    &D_00717258[115], &D_00717258[117], &D_00717258[1], &D_00717258[119], &D_00717258[2],
    &D_00717258[116], &D_00717258[113], &D_00717258[57], &D_00717258[27], &D_00717258[20],
    &D_00717258[47], &D_00717258[3], &D_00717258[4], &D_00717258[37], &D_00717258[5],
    &D_00717258[44], &D_00717258[120], &D_00717258[58], &D_00717258[59], &D_00717258[108],
    &D_00717258[112], &D_00717258[6], &D_00717258[7], &D_00717258[8], &D_00717258[65],
    &D_00717258[28], &D_00717258[9], &D_00717258[10], &D_00717258[68], &D_00717258[69],
    &D_00717258[21], &D_00717258[22], &D_00717258[23], &D_00717258[24], &D_00717258[25],
    &D_00717258[26], &D_00717258[48], &D_00717258[49], &D_00717258[50], &D_00717258[51],
    &D_00717258[52], &D_00717258[53], &D_00717258[54], &D_00717258[55], &D_00717258[56],
    &D_00717258[71], &D_00717258[72], &D_00717258[73], &D_00717258[74], &D_00717258[75],
    &D_00717258[76], &D_00717258[77], &D_00717258[78], &D_00717258[79], &D_00717258[139],
    &D_00717258[137],
};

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

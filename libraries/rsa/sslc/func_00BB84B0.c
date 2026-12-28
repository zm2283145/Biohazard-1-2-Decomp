// cc: ee-gcc2.9-991111+as210 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > func_00BB84B0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   OBJ_sn2nid: the numeric identifier for a short name.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB84B0.c. */

#include "nethttp/sslc/asn1.h"

typedef struct lhash_st LHASH;

extern char *lh_retrieve(LHASH *lh, char *data);

extern ASN1_OBJECT D_00717258[];

ASN1_OBJECT *D_00717F78[100] = {
    &D_00717258[91], &D_00717258[93], &D_00717258[92], &D_00717258[94], &D_00717258[14],
    &D_00717258[108], &D_00717258[110], &D_00717258[109], &D_00717258[111], &D_00717258[13],
    &D_00717258[107], &D_00717258[31], &D_00717258[30], &D_00717258[29], &D_00717258[32],
    &D_00717258[43], &D_00717258[60], &D_00717258[62], &D_00717258[33], &D_00717258[44],
    &D_00717258[61], &D_00717258[63], &D_00717258[45], &D_00717258[80], &D_00717258[116],
    &D_00717258[66], &D_00717258[113], &D_00717258[70], &D_00717258[67], &D_00717258[48],
    &D_00717258[99], &D_00717258[101], &D_00717258[34], &D_00717258[35], &D_00717258[36],
    &D_00717258[46], &D_00717258[15], &D_00717258[3], &D_00717258[4], &D_00717258[114],
    &D_00717258[95], &D_00717258[57], &D_00717258[17], &D_00717258[18], &D_00717258[98],
    &D_00717258[37], &D_00717258[39], &D_00717258[38], &D_00717258[40], &D_00717258[5],
    &D_00717258[97], &D_00717258[120], &D_00717258[122], &D_00717258[121], &D_00717258[123],
    &D_00717258[117], &D_00717258[124], &D_00717258[19], &D_00717258[7], &D_00717258[8],
    &D_00717258[96], &D_00717258[104], &D_00717258[119], &D_00717258[42], &D_00717258[65],
    &D_00717258[115], &D_00717258[100], &D_00717258[41], &D_00717258[64], &D_00717258[105],
    &D_00717258[16], &D_00717258[106], &D_00717258[102], &D_00717258[0], &D_00717258[125],
    &D_00717258[90], &D_00717258[87], &D_00717258[89], &D_00717258[103], &D_00717258[88],
    &D_00717258[126], &D_00717258[86], &D_00717258[83], &D_00717258[81], &D_00717258[137],
    &D_00717258[72], &D_00717258[76], &D_00717258[74], &D_00717258[58], &D_00717258[79],
    &D_00717258[71], &D_00717258[78], &D_00717258[59], &D_00717258[75], &D_00717258[73],
    &D_00717258[139], &D_00717258[77], &D_00717258[84], &D_00717258[85], &D_00717258[82],
};

typedef struct added_obj_st {
    int type;
    ASN1_OBJECT *obj;
} ADDED_OBJ;

extern LHASH *added;

extern int sn_cmp(ASN1_OBJECT **ap, ASN1_OBJECT **bp);

#ifdef VERSION_F2
extern char D_00705FD8[];
extern char D_0070C190[];
extern char D_0070C1A0[];
#else
extern char D_00716FD8[];
extern char D_0071D190[];
extern char D_0071D1A0[];
#endif

#ifdef VERSION_F2
ASN1_OBJECT D_00717258[1] = {
    { D_0070C1A0, D_0070C190, 0, 1, (unsigned char *)D_00705FD8, 0 },
};
#else
ASN1_OBJECT D_00717258[1] = {
    { D_0071D1A0, D_0071D190, 0, 1, (unsigned char *)D_00716FD8, 0 },
};
#endif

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

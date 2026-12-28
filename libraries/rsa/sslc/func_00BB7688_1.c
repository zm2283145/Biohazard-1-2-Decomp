// cc: ee-gcc2.9-991111+as210 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > func_00BB7688_1.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   init_added: creates the table of objects added at run time, once.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7688.c. */

typedef struct lhash_node_st {
    char *data;
    struct lhash_node_st *next;
    unsigned long hash;
} LHASH_NODE;

typedef struct lhash_st {
    LHASH_NODE **b;
    int (*comp)();
    unsigned long (*hash)();
    unsigned int num_nodes;
    unsigned int num_alloc_nodes;
    unsigned int p;
    unsigned int pmax;
    unsigned long up_load;
    unsigned long down_load;
    unsigned long num_items;
    unsigned long num_expands;
    unsigned long num_expand_reallocs;
    unsigned long num_contracts;
    unsigned long num_contract_reallocs;
    unsigned long num_hash_calls;
    unsigned long num_comp_calls;
    unsigned long num_insert;
    unsigned long num_replace;
    unsigned long num_delete;
    unsigned long num_no_delete;
    unsigned long num_retrieve;
    unsigned long num_retrieve_miss;
    unsigned long num_hash_comps;
    int error;
} LHASH;

typedef struct asn1_object_st {
    const char *sn;
    const char *ln;
    int nid;
    int length;
    unsigned char *data;
    int flags;
} ASN1_OBJECT;

typedef struct added_obj_st {
    int type;
    ASN1_OBJECT *obj;
} ADDED_OBJ;

extern LHASH *added;

extern unsigned long add_hash(ADDED_OBJ *ca);

extern int add_cmp(ADDED_OBJ *ca, ADDED_OBJ *cb);

/* The objects added at run time (OBJ_obj2nid): none at first. */
LHASH *added = 0;

// src: PES6 src/overlays/https/func_00BB7688.c func_00BB7688
int init_added(void) {
    if (added != ((void *)0)) {
        return 1;
    }
    added = lh_new(add_hash, add_cmp);
    return added != ((void *)0);
}

// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BB6020.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   lh_new: an empty hash table of 16 buckets (8 in use), with strcmp and lh_strhash as the defaults.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB6020.c. */

#include "nethttp/sslc/mem.h"

typedef unsigned int size_t;

extern int strcmp(const char *, const char *);

typedef struct lhash_node_st LHASH_NODE;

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

extern unsigned long lh_strhash(char *c);

// src: PES6 src/overlays/https/func_00BB6020.c func_00BB6020
LHASH *lh_new(unsigned long (*h)(), int (*c)()) {
    LHASH *ret;
    int i;
    if ((ret = (LHASH *)R_malloc(sizeof(LHASH))) == ((void *)0)) {
        goto err0;
    }
    if ((ret->b = (LHASH_NODE **)R_malloc((sizeof(LHASH_NODE *)) * 16)) == ((void *)0)) {
        goto err1;
    }
    for (i = 0; i < 16; i++) {
        ret->b[i] = (void *)0;
    }

    ret->comp = (c == ((void *)0)) ? ((int (*)())strcmp) : (c);
    ret->hash = (h == ((void *)0)) ? ((unsigned long (*)())lh_strhash) : (h);
    ret->num_nodes = 16 / 2;
    ret->num_alloc_nodes = 16;
    ret->p = 0;
    ret->pmax = 16 / 2;
    ret->up_load = 2 * 256;
    ret->down_load = 256;
    ret->num_items = 0;
    ret->num_expands = 0;
    ret->num_expand_reallocs = 0;
    ret->num_contracts = 0;
    ret->num_contract_reallocs = 0;
    ret->num_hash_calls = 0;
    ret->num_comp_calls = 0;
    ret->num_insert = 0;
    ret->num_replace = 0;
    ret->num_delete = 0;
    ret->num_no_delete = 0;
    ret->num_retrieve = 0;
    ret->num_retrieve_miss = 0;
    ret->num_hash_comps = 0;
    ret->error = 0;
    return ret;
err1:
    R_free((char *)((char *)ret));

err0:
    return (void *)0;
}

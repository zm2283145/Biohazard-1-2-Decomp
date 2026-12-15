// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BB6020_f2.c */
/* netdnas (File 2): creates an empty hash table with sixteen bucket slots, eight in use; the string hash and strcmp are
   the defaults. RCOM 1.1.0, the crypto library under the overlay's SSL-C.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB6020.c. */
#include "http/ssleay_091b_types.h"

extern int strcmp(const char *a, const char *b);
extern unsigned long D_006D5F40(char *text); /* likely lh_strhash */
extern void *func_006E0128(size_t size); /* likely Malloc */
extern void func_006E0178(void *memory); /* likely Free */

/* likely: lh_new (high; SSLeay's lhash.c function: every LHASH member set in order) */
// src: PES6 src/overlays/https/func_00BB6020.c func_00BB6020
LHASH *func_006E6010(unsigned long (*h)(), int (*c)()) {
    LHASH *ret;
    int i;
    if ((ret = (LHASH *)func_006E0128(sizeof(LHASH))) == 0) {
        goto err0;
    }
    if ((ret->b = (LHASH_NODE **)func_006E0128((sizeof(LHASH_NODE *)) * 16)) == 0) {
        goto err1;
    }
    for (i = 0; i < 16; i++) {
        ret->b[i] = 0;
    }

    ret->comp = (c == 0) ? ((int (*)())strcmp) : (c);
    ret->hash = (h == 0) ? ((unsigned long (*)())D_006D5F40) : (h);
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
    func_006E0178(ret);

err0:
    return 0;
}

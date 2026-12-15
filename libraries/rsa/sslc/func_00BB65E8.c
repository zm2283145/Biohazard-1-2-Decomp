// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BB65E8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   contract: the hash table's shrink step: merges the last bucket back into its split partner, halving the array when
   a round ends.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB65E8.c. */

typedef unsigned int size_t;

extern void *R_realloc(void *__r, size_t __size, size_t oldBytes);

typedef struct lhash_node_st {
    unsigned char reserved_00[4];
    struct lhash_node_st *next;
    unsigned char reserved_08[8];
} LHASH_NODE;

typedef struct lhash_st {
    LHASH_NODE **b;
    unsigned char reserved_04[8];
    unsigned int num_nodes;
    unsigned int num_alloc_nodes;
    unsigned int p;
    unsigned int pmax;
    unsigned char reserved_1c[44];
    unsigned long num_contracts;
    unsigned long num_contract_reallocs;
    unsigned char reserved_58[72];
    int error;
    unsigned char reserved_a4[4];
} LHASH;

// src: PES6 src/overlays/https/func_00BB65E8.c func_00BB65E8
void contract(LHASH *lh) {
    LHASH_NODE **n;
    LHASH_NODE *n1;
    LHASH_NODE *np;
    np = lh->b[(lh->p + lh->pmax) - 1];
    lh->b[(lh->p + lh->pmax) - 1] = (void *)0;
    if (lh->p == 0) {
        n = (LHASH_NODE **)R_realloc((char *)lh->b, (lh->num_alloc_nodes >> 1) * (sizeof(*n)),
                                     (unsigned int)((sizeof(LHASH_NODE *)) * lh->num_alloc_nodes));
        if (n == ((void *)0)) {
            lh->error++;
            return;
        }
        lh->num_contract_reallocs++;
        lh->num_alloc_nodes /= 2;
        lh->pmax /= 2;
        lh->p = lh->pmax - 1;
        lh->b = n;
    } else {
        lh->p--;
    }
    lh->num_nodes--;
    lh->num_contracts++;
    n1 = lh->b[(int)lh->p];
    if (n1 == ((void *)0)) {
        lh->b[(int)lh->p] = np;
    } else {
        while (n1->next != ((void *)0)) {
            n1 = n1->next;
        }

        n1->next = np;
    }
}

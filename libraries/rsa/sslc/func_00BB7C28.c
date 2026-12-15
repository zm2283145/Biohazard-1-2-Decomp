// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BB7C28.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   OBJ_NAME_cleanup: removes the names of one type, or with a negative type everything including the tables.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7C28.c. */

typedef struct lhash_st {
    unsigned char reserved_00[40];
    unsigned long down_load;
    unsigned char reserved_30[120];
} LHASH;

extern void lh_free(LHASH *lh);

typedef struct stack_st STACK;

extern void sk_free(STACK *);

typedef struct obj_name_st OBJ_NAME;

extern LHASH *D_00716FC0;

extern STACK *names_cmp;

extern STACK *names_hash;

extern STACK *D_00716FD0;

extern int free_type;

extern void names_lh_free(OBJ_NAME *onp, int type);

// src: PES6 src/overlays/https/func_00BB7C28.c func_00BB7C28
void OBJ_NAME_cleanup(int type) {
    unsigned long down_load;
    if (D_00716FC0 == ((void *)0)) {
        return;
    }
    free_type = type;
    down_load = D_00716FC0->down_load;
    D_00716FC0->down_load = 0;
    lh_doall(D_00716FC0, names_lh_free);
    if (type < 0) {
        lh_free(D_00716FC0);
        sk_free(names_hash);
        sk_free(names_cmp);
        sk_free(D_00716FD0);
        D_00716FC0 = (void *)0;
        names_hash = (void *)0;
        names_cmp = (void *)0;
        D_00716FD0 = (void *)0;
    } else {
        D_00716FC0->down_load = down_load;
    }
}

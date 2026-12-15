// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB7F70.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   OBJ_cleanup: frees every object added at run time.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7F70.c. */

#include "http/ssleay_091b_types.h"

extern void lh_free(LHASH *lh);

typedef struct added_obj_st {
    int type;
    ASN1_OBJECT *obj;
} ADDED_OBJ;

extern LHASH *added;

extern void cleanup1(ADDED_OBJ *a);

extern void cleanup2(ADDED_OBJ *a);

extern void cleanup3(ADDED_OBJ *a);

// src: PES6 src/overlays/https/func_00BB7F70.c func_00BB7F70
void OBJ_cleanup(void) {
    if (added == 0) {
        return;
    }
    added->down_load = 0;
    lh_doall(added, cleanup1);
    lh_doall(added, cleanup2);
    lh_doall(added, cleanup3);
    lh_free(added);
    added = (void *)0;
}

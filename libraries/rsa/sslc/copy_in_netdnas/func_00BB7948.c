// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_00BB7948.c */
/* netdnas: looks a name up in the object name table, following up to ten aliases unless the caller asks for the alias
   entry itself (bit 0x8000 of type). RCOM 1.1.0, the crypto library under the overlay's SSL-C.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7948.c. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define func_006E6368 func_006D5AA0
#define func_006E7678 func_006D6DB0
#define D_00756690 f2_D_00742490
#endif

#include "http/object_names.h"

extern LHASH *D_00756690;                           /* the name table */
extern char *func_006E6368(LHASH *lh, char *data);  /* likely lh_retrieve */
extern int func_006E7678();                         /* likely OBJ_NAME_init */

/* likely: OBJ_NAME_get (high; SSLeay's o_names.c function: same alias bit and ten-step limit) */
// src: PES6 src/overlays/https/func_00BB7948.c func_00BB7948
char *func_006E7938(char *name, int type) {
    OBJ_NAME on;
    OBJ_NAME *ret;
    int num = 0;
    int alias;
    if (name == 0) {
        return 0;
    }
    if ((D_00756690 == 0) && (!func_006E7678())) {
        return 0;
    }
    alias = type & 0x8000;
    type &= ~0x8000;
    on.name = name;
    on.type = type;
    for (;;) {
        ret = (OBJ_NAME *)func_006E6368(D_00756690, (char *)(&on));
        if (ret == 0) {
            return 0;
        }
        if (ret->alias && (!alias)) {
            if ((++num) > 10) {
                return 0;
            }
            on.name = ret->data;
        } else {
            return ret->data;
        }
    }
}

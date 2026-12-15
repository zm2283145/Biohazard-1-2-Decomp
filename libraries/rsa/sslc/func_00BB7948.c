// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB7948.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   OBJ_NAME_get: looks a name up, following up to ten aliases.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7948.c. */

#include "http/object_names.h"

extern char *lh_retrieve(LHASH *lh, char *data);

extern LHASH *D_00716FC0;

extern int OBJ_NAME_init();

// src: PES6 src/overlays/https/func_00BB7948.c func_00BB7948
char *OBJ_NAME_get(char *name, int type) {
    OBJ_NAME on;
    OBJ_NAME *ret;
    int num = 0;
    int alias;
    if (name == 0) {
        return (void *)0;
    }
    if ((D_00716FC0 == 0) && (!OBJ_NAME_init())) {
        return (void *)0;
    }
    alias = type & 0x8000;
    type &= ~0x8000;
    on.name = name;
    on.type = type;
    for (;;) {
        ret = (OBJ_NAME *)lh_retrieve(D_00716FC0, (char *)(&on));
        if (ret == 0) {
            return (void *)0;
        }
        if (ret->alias && (!alias)) {
            if ((++num) > 10) {
                return (void *)0;
            }
            on.name = ret->data;
        } else {
            return ret->data;
        }
    }
}

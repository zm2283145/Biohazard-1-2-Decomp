// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB7858.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   obj_name_cmp: orders two names by type, then by the type's compare function.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7858.c. */

#include "http/object_names.h"

extern int strcmp(const char *, const char *);

extern STACK *names_cmp;

// src: PES6 src/overlays/https/func_00BB7858.c func_00BB7858
int obj_name_cmp(OBJ_NAME *a, OBJ_NAME *b) {
    int ret;
    int (*cmp)();
    ret = a->type - b->type;
    if (ret == 0) {
        if ((names_cmp != 0) && (names_cmp->num > a->type)) {
            cmp = (int (*)())names_cmp->data[a->type];
            ret = cmp(a->name, b->name);
        } else {
            ret = strcmp(a->name, b->name);
        }
    }
    return ret;
}

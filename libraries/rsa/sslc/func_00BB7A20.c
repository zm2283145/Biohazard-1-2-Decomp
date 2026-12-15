// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB7A20.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: OBJ_NAME_add.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7A20.c. */

#include "nethttp/sslc/mem.h"
#include "http/object_names.h"

extern char *lh_insert(LHASH *lh, char *data);

extern LHASH *D_00716FC0;

extern STACK *D_00716FD0;

extern int OBJ_NAME_init();

/* @bug: when lh_insert fails, the new entry is not freed. */
// src: PES6 src/overlays/https/func_00BB7A20.c func_00BB7A20
int OBJ_NAME_add(char *name, int type, char *data) {
    void (*f)();
    OBJ_NAME *onp;
    OBJ_NAME *ret;
    int alias;
    if ((D_00716FC0 == 0) && (!OBJ_NAME_init())) {
        return 0;
    }
    alias = type & 0x8000;
    type &= ~0x8000;
    onp = (OBJ_NAME *)R_malloc(sizeof(OBJ_NAME));
    if (onp == 0) {
        return 0;
    }
    onp->name = name;
    onp->alias = alias;
    onp->type = type;
    onp->data = data;
    ret = (OBJ_NAME *)lh_insert(D_00716FC0, (char *)onp);
    if (ret != 0) {
        if ((D_00716FD0 != 0) && (D_00716FD0->num > ret->type)) {
            f = (void (*)())D_00716FD0->data[ret->type];
            f(ret->name, ret->type, ret->data);
        }
        R_free((char *)((char *)ret));
    } else {
        if (D_00716FC0->error) {
            return 0;
        }
    }
    return 1;
}

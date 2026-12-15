// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB7B40.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   OBJ_NAME_remove: removes a name and runs its type's free function on it.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7B40.c. */

#include "nethttp/sslc/mem.h"
#include "http/object_names.h"

extern char *lh_delete(LHASH *lh, char *data);

extern LHASH *D_00716FC0;

extern STACK *D_00716FD0;

/* @bug: a type registered without a free function has a null slot, which is called. SSLeay does the same. */
// src: PES6 src/overlays/https/func_00BB7B40.c func_00BB7B40
int OBJ_NAME_remove(char *name, int type) {
    OBJ_NAME on;
    OBJ_NAME *ret;
    void (*f)();
    if (D_00716FC0 == 0) {
        return 0;
    }
    type &= ~0x8000;
    on.name = name;
    on.type = type;
    ret = (OBJ_NAME *)lh_delete(D_00716FC0, (char *)(&on));
    if (ret != 0) {
        if ((D_00716FD0 != 0) && (D_00716FD0->num > type)) {
            f = (void (*)())D_00716FD0->data[type];
            f(ret->name, ret->type, ret->data);
        }
        R_free((char *)((char *)ret));
        return 1;
    } else {
        return 0;
    }
}

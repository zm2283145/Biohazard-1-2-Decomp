// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BB7A20_f1.c */
/* netdnas (File 1): adds a name and its data to the object name table, calling the type's release routine on an entry
   it replaces. Returns 1, or 0 when it cannot. RCOM 1.1.0, the crypto library under the overlay's SSL-C.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7A20.c. */
#include "ssl/netdnas_sslc.h"
#include "http/object_names.h"

extern LHASH *D_00756690; /* the name table */
extern STACK *D_007566A0; /* each type's release routine, by type */
extern int func_006E7678(); /* likely OBJ_NAME_init */

/* @bug: the new entry is not freed when the table's insert fails. */
/* likely: OBJ_NAME_add (high; SSLeay's o_names.c function: same alias bit, insert and release of the old entry) */
// src: PES6 src/overlays/https/func_00BB7A20.c func_00BB7A20
int func_006E7A10(char *name, int type, char *data) {
    void (*f)();
    OBJ_NAME *onp;
    OBJ_NAME *ret;
    int alias;
    if ((D_00756690 == 0) && (!func_006E7678())) {
        return 0;
    }
    alias = type & 0x8000;
    type &= ~0x8000;
    onp = (OBJ_NAME *)func_006F09F0(sizeof(OBJ_NAME));
    if (onp == 0) {
        return 0;
    }
    onp->name = name;
    onp->alias = alias;
    onp->type = type;
    onp->data = data;
    ret = (OBJ_NAME *)func_006E61C0(D_00756690, (char *)onp);
    if (ret != 0) {
        if ((D_007566A0 != 0) && (D_007566A0->num > ret->type)) {
            f = (void (*)())D_007566A0->data[ret->type];
            f(ret->name, ret->type, ret->data);
        }
        func_006F0A40(ret);
    } else {
        if (D_00756690->error) {
            return 0;
        }
    }
    return 1;
}

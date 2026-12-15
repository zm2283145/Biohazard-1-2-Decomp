// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BB7A20_f2.c */
/* netdnas (File 2): adds a name and its data to the object name table, calling the type's release routine on an entry
   it replaces. Returns 1, or 0 when it cannot. The same C as File 1's func_006E7A10. RCOM 1.1.0, the crypto library
   under the overlay's SSL-C.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7A20.c. */
#include "http/object_names.h"

extern LHASH *D_00742490;                           /* the name table */
extern STACK *D_007424A0;                           /* each type's release routine, by type */
extern char *func_006D58F8(LHASH *lh, char *data);  /* likely lh_insert */
extern int func_006D6DB0();                         /* likely OBJ_NAME_init */
extern void *func_006E0128(size_t size);            /* likely Malloc */
extern void func_006E0178(void *memory);            /* likely Free */

/* @bug: the new entry is not freed when the table's insert fails. */
/* likely: OBJ_NAME_add (high; the same bytes' shape as File 1's func_006E7A10, SSLeay's o_names.c function) */
// src: PES6 src/overlays/https/func_00BB7A20.c func_00BB7A20
int func_006D7148(char *name, int type, char *data) {
    void (*f)();
    OBJ_NAME *onp;
    OBJ_NAME *ret;
    int alias;
    if ((D_00742490 == 0) && (!func_006D6DB0())) {
        return 0;
    }
    alias = type & 0x8000;
    type &= ~0x8000;
    onp = (OBJ_NAME *)func_006E0128(sizeof(OBJ_NAME));
    if (onp == 0) {
        return 0;
    }
    onp->name = name;
    onp->alias = alias;
    onp->type = type;
    onp->data = data;
    ret = (OBJ_NAME *)func_006D58F8(D_00742490, (char *)onp);
    if (ret != 0) {
        if ((D_007424A0 != 0) && (D_007424A0->num > ret->type)) {
            f = (void (*)())D_007424A0->data[ret->type];
            f(ret->name, ret->type, ret->data);
        }
        func_006E0178(ret);
    } else {
        if (D_00742490->error) {
            return 0;
        }
    }
    return 1;
}

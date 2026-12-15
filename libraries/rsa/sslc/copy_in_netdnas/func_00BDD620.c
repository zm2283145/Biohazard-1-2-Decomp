// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_00BDD620.c */
/* netdnas: takes another reference to a store object's certificate. */

#include "ssl/netdnas_sslc.h"

extern void func_00712118(X509 *x); /* likely X509_up_ref */

/* likely: X509_OBJECT_up_ref_count (high; byte-identical siblings in nethttp, told apart by their order and spacing,
   which are the same here; name held: already a symbol of the game) */
// src: PES6 src/overlays/https/func_00BDD620.c func_00BDD620
void func_0070CD30(X509_OBJECT *object) {
    if (object->type == 1) {
        func_00712118(object->data.x509);
    }
}

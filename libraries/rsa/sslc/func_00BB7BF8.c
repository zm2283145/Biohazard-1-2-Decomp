// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB7BF8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   names_lh_free: removes an entry during OBJ_NAME_cleanup when its type is the one being cleared (or all are).
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7BF8.c. */

#include "http/object_names.h"

extern int free_type;

extern int OBJ_NAME_remove(const char *, int);

// src: PES6 src/overlays/https/func_00BB7BF8.c func_00BB7BF8
void names_lh_free(OBJ_NAME *entry) {
    if (free_type < 0 || free_type == entry->type) {
        OBJ_NAME_remove(entry->name, entry->type);
    }
}

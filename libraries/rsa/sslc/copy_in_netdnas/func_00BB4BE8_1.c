// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_00BB4BE8_1.c */
/* netdnas: looks up a cipher by its numeric object identifier, through its short name. */

/* the shared donor headers' names for what this file uses; a comment gives the likely name */
#define func_00BB4AD0 func_006E4F98 /* EVP_OBJ_get_cipherbyname */
#define func_00BB8220 func_006E8210 /* OBJ_nid2sn */

#include "http/algorithm_lookup.h"

/* likely: EVP_OBJ_get_cipherbynid (high; byte-identical siblings in nethttp, told apart by their order and spacing,
   which are the same here; name held: already a symbol of the game) */
// src: PES6 src/overlays/https/func_00BB4BE8.c func_00BB4BE8
const EVP_CIPHER *func_006E50B0(int nid) {
    return func_006E4F98(func_006E8210(nid));
}

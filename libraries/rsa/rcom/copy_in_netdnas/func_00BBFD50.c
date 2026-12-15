// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BBFD50.c */
/* netdnas: allocates one empty extra item. */

#include "ssl/netdnas_sslc.h"

extern void *memset(void *destination, int fill, u32 size);

/* likely: R_EITEM_new (high; byte-identical siblings in nethttp, told apart by their order and spacing, which are
   the same here; name held: already a symbol of the game) */
// src: PES6 src/overlays/https/func_00BBFD50.c func_00BBFD50
SslcEitem *func_006EFA10(void) {
    SslcEitem *record = func_006F09F0(sizeof(*record));

    if (!record) {
        return 0;
    }
    memset(record, 0, sizeof(*record));
    record->flags = 1;
    return record;
}

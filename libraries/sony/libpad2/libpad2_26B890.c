// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libpad2 > libpad2_26B890.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libdbc/libdbc_26B890.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_004FBB88 pad2_info

#include "libgcc/types_7.h"

typedef struct { char pad[0x7C]; int priority; } Item;
typedef struct { char pad[0x10]; Item* items; char pad14[0x334 - 0x14]; } Slot;
extern Slot D_004FBB88[];
extern void SyncDCache(Item* a, Item* b);


/* Processes the slot's item block and returns whichever of its first two items has higher priority. */
// src: SYPHON src/lib/libdbc/libdbc_26B890.c scePad2GetSide
Item* scePad2GetSide(int idx) {
    Item* pair[2];
    Item* base = D_004FBB88[idx].items;
    pair[1] = (Item*)((char*)base + 0x80);
    pair[0] = base;
    SyncDCache(base, (Item*)((char*)base + 0xFF));
    return pair[pair[0]->priority < pair[1]->priority];
}


/* merge_units: end func_0026B890 */

/* merge_units: begin func_0026B8F8 */
/* Processes the slot's item block and returns whichever of its first two items has higher priority. */
// src: SYPHON src/lib/libdbc/libdbc_26B890.c scePad2GetSide2
Item* scePad2GetSide2(int idx) {
    Item* pair[2];
    Item* base = D_004FBB88[idx].items;
    pair[1] = (Item*)((char*)base + 0x80);
    pair[0] = base;
    SyncDCache(base, (Item*)((char*)base + 0x100));
    return pair[pair[0]->priority < pair[1]->priority];
}


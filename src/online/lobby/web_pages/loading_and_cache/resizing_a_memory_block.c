/* BOTH GAMES | online > lobby > web pages > loading and cache > resizing_a_memory_block.c */
/* NETWK.BIN: gives a block of the browser's heap a new size.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_ao01.c. */
#include "capcom/lobby_f.h"
#include "open_source_newlib_decls.h"

typedef struct MCELL {
    s32 size;           /* 0x0 */
    u8 *ptr;            /* 0x4 */
    struct MCELL *next; /* 0x8 */
} MCELL;

MCELL *_inet_mem_get_this_cell(u8 *p);
u8 *BsMemAlloc(u32 size);
void BsMemFree(u8 *p);

/* Gives block p a new size (rounded up to 16 bytes, and 16 more when it already is): a new block with the old one's
   contents. Returns it, or 0 when p is not a block or the memory is used up.
   @bug: the old block is freed before its contents are copied.
   @bug: the size is rounded up before the test for size 0, so the test never fires and a size of 0 gets a 16-byte
   block instead of freeing p.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005E8590
u8 *BsMemRealloc(u8 *p, u32 size) {
    u8 *q;
    s32 old;
    MCELL *c;

    size = size + (0x10 - (size & 0xF));
    if (p == 0) {
        return BsMemAlloc(size);
    }
    if (size == 0) {
        BsMemFree(p);
        return 0;
    }
    c = _inet_mem_get_this_cell(p);
    if (c == 0) {
        return 0;
    }
    old = c->size;
    q = BsMemAlloc(size);
    if (q == 0) {
        return 0;
    }
    BsMemFree(p);
    if (old < size) {
        memmove(q, p, old);
    } else {
        memmove(q, p, size);
    }
    return q;
}

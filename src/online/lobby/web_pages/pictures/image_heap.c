/* BOTH GAMES | online > lobby > web pages > pictures > image_heap.c */
/* NETWK.BIN: the heap pictures are unpacked in: setting it up, and zlib's calls to it. */

#include "common.h"
#include "libc/string_3.h"
#include "netwk_browser.h"
#include "image_heap_decls.h"

void pool_free(void *opaque, void *p);
#define IMG_HEAP_CELLS 64
#define IMG_HEAP_LAST_CELL 63

extern NetMemCell gImageHeapCells[IMG_HEAP_CELLS];     /* the image heap's cells: used, address, next */

/* zlib's allocation callback: the picture decoder takes its memory from the browser's own pool, not the system's.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1-SYM lobby 0x005ED6E0
void *zcalloc(void *opaque, u32 items, u32 size) {
    return _zlib_calloc(opaque, items, size);
}

/* zlib's free callback: gives the memory back to that pool.
   File 1 JP/US + File 2 only.
   Both games. */
void zcfree(void *opaque, void *p) {
    pool_free(opaque, p);
}

/* Empties the image heap (the 64 KiB at NetBrowserWork.imgHeap) and sets it up as one free block: the cell list has a
   first cell that marks 16 bytes just before the heap as used, linked to a last cell that marks the end of the heap.
   File 1 JP/US + File 2 only.
   Both games. */
void Img_InitHeap(void) {
    memset(gImageHeapCells, 0, sizeof(gImageHeapCells));
    gImageHeapCells[IMG_HEAP_LAST_CELL].next = NULL;
    gImageHeapCells[0].used = 0x10;
    gImageHeapCells[0].next = &gImageHeapCells[IMG_HEAP_LAST_CELL];
    gImageHeapCells[IMG_HEAP_LAST_CELL].used = 1;
    gImageHeapCells[0].id = (s32)(gBrowserWork->imgHeap - 0x10);
    gImageHeapCells[IMG_HEAP_LAST_CELL].id = (s32)(gBrowserWork->imgHeap + sizeof(gBrowserWork->imgHeap));
    memset(gBrowserWork->imgHeap, 0, sizeof(gBrowserWork->imgHeap));
}

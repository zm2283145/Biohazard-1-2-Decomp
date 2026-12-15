/* BOTH GAMES | online > lobby > web pages > pictures > image_heap.c */
/* NETWK.BIN: the heap pictures are unpacked in: setting it up, and zlib's calls to it. */
#include "common.h"
#include "netwk_browser.h"

void *_zlib_calloc(void *opaque, u32 items, u32 size);
void pool_free(void *opaque, void *p);
extern NetMemCell gImageHeapCells[0x40];     /* the image heap's cells: used, address, next */
void *memset(void *dst, s32 c, u32 n);

/* zlib's allocation callback. */
// src: MH1-SYM lobby 0x005ED6E0
void *zcalloc(void *opaque, u32 items, u32 size) {
    return _zlib_calloc(opaque, items, size);
}

/* zlib's free callback. */
void zcfree(void *opaque, void *p) {
    pool_free(opaque, p);
}

/* Empties the image heap, the 0x10000 bytes at the browser work's 0x1A000: a first cell of 0x10 bytes before it, linked
   to the last cell, which marks its end. */
void Img_InitHeap(void) {
    memset(gImageHeapCells, 0, sizeof(gImageHeapCells));
    gImageHeapCells[0x3F].next = NULL;
    gImageHeapCells[0].used = 0x10;
    gImageHeapCells[0].next = &gImageHeapCells[0x3F];
    gImageHeapCells[0x3F].used = 1;
    gImageHeapCells[0].id = (s32)((u8 *)D_0023C08C + 0x19FF0);
    gImageHeapCells[0x3F].id = (s32)((u8 *)D_0023C08C + 0x2A000);
    memset((u8 *)D_0023C08C + 0x1A000, 0, 0x10000);
}

/* BOTH GAMES | engine > memory > frame_memory.c */
/* A frame allocator (fms): memory is taken from either end of one area and given back by returning to a saved frame. */
#include "system.h"

#define ALIGN_UP(x, a) (~((a) - 1) & ((x) + (a) - 1))

/* fmsInitialize: frame memory allocator, initialize.
   Sets up heap over size bytes (rounded up to align) from start, both ends aligned to align, with nothing allocated.
   Returns 1.
   Both games. */
// src: MH2 0x001831C0
// src: MH1-SYM 0x0016ABB0
s32 fmsInitialize(LinearHeap *heap, u32 mem, u32 size, s32 align) {
    heap->mem = mem;
    heap->align = align;
    size = ALIGN_UP(size, align);
    heap->start = ALIGN_UP((u32)heap->mem, heap->align); /* match: the no-op cast orders the loads */
    heap->end = ALIGN_UP(heap->mem + size, heap->align);
    heap->lo = heap->start;
    heap->hi = heap->end;
    return 1;
}

/* Takes size bytes (rounded up to the heap's alignment) from the bottom of a linear heap, or from its top when
   fromTop is set; returns 0 when it is full.
   Both games. */
u32 fmsAllocMemory(LinearHeap *heap, u32 size, s32 fromTop) {
    u32 p;

    size = ALIGN_UP(size, heap->align);
    p = heap->lo;
    if (heap->hi < p + size) {
        return 0;
    }
    if (fromTop) {
        heap->hi -= size;
        return heap->hi;
    }
    heap->lo = p + size;
    return p;
}

/* fmsGetFrame: frame memory allocator, get frame.
   Records a heap's current position (the bottom or the top, by slot) in a mark.
   Both games. */
// src: MH1 0x0016AC90
s32 fmsGetFrame(LinearHeap *heap, s32 slot, u32 *mark) {
    /* match: lo and hi lie side by side and slot indexes them as an array, as in the original; choosing between
       the two members takes two instructions more (tried) */
    mark[0] = (&heap->lo)[slot];
    mark[1] = slot;
    return 1;
}

/* fmsReleaseFrame: frame memory allocator, release frame.
   Puts a heap's position back to a mark, freeing everything allocated since.
   Both games. */
// src: MH1 0x0016ACB0
void fmsReleaseFrame(LinearHeap *heap, u32 *mark) {
    (&heap->lo)[mark[1]] = mark[0];     /* match: as in fmsGetFrame */
}

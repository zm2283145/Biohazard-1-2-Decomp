#ifndef PLMEM_H
#define PLMEM_H

#include "common.h"

/* The movable-block heap (plmem, block_heap.c): blocks addressed by handles (1-based indices into a table of
   HeapBlock records), kept in a list ordered by address so that they can be compacted (moved together) when a
   request doesn't fit. system_heap.c holds the game's main one. */

#define HEAP_NONE 0xFFFF /* no record: the end of the block list, or every record in use */
#define HEAP_ALIGN(x, a) (~((a) - 1) & ((x) + (a) - 1))

typedef struct HeapBlock {
    u32 addr;  /* 0x0 */
    u32 size;  /* 0x4: 0 when the record is free */
    s16 align; /* 0x8 */
    s16 flags; /* 0xA: always 0 */
    u16 prev;  /* 0xC: the neighbours by address; HEAP_NONE at the ends */
    u16 next;  /* 0xE */
} HeapBlock;

typedef struct Heap {
    s32 count;         /* 0x00: records in blocks */
    u32 size;          /* 0x04: bytes managed */
    HeapBlock *blocks; /* 0x08 */
    s32 upward;        /* 0x0C: 1: blocks go from the base up, 0: from the base down */
    u32 cur;           /* 0x10: where the next block goes */
    u32 base;          /* 0x14: the aligned start (upward) or end */
    s32 align;         /* 0x18 */
    u32 used;          /* 0x1C: bytes in blocks */
    u32 reserved;      /* 0x20 */
    s32 first;         /* 0x24: the first block of the list; HEAP_NONE when there are none */
} Heap;

void plmemInit(Heap *heap, HeapBlock *blocks, s32 count, u32 start, u32 size, s32 align, s32 upward);
s32 plmemRegister(Heap *heap, u32 size);
s32 plmemRegisterAlign(Heap *heap, u32 size, s32 align);
s32 plmemRegisterS(Heap *heap, u32 size);
u32 plmemTemporaryUse(Heap *heap, u32 size);
u32 plmemRetrieve(Heap *heap, s32 handle);
s32 plmemRelease(Heap *heap, s32 handle);
u32 plmemCompact(Heap *heap);
u32 plmemGetFreeSpace(Heap *heap);

#endif

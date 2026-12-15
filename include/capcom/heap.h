#ifndef HEAP_H
#define HEAP_H

/*
 * The boot ELF's memory managers.
 *
 * Heap: blocks addressed by handles (1-based indices into a table of
 * HeapBlock records), kept in a list ordered by address so that they can be
 * compacted (moved together) when a request doesn't fit. The main heap is
 * gHeap (0x2491B0), with 12288 records (gHeapBlocks).
 *
 * LinearHeap: a range allocated from both ends, released back to a saved
 * position (a LinearMark).
 */
#include "capcom/common_9.h"
#include "plmem.h"


typedef struct LinearHeap {
    u32 start;          /* 0x00 */
    u32 lo;             /* 0x04 aligned start */
    u32 hi;             /* 0x08 aligned end */
    u32 pos[2];         /* 0x0C [0] allocated up to here from lo; [1] down to here from hi */
    s32 align;          /* 0x14 */
} LinearHeap;

typedef struct LinearMark {
    u32 pos;
    s32 side;
} LinearMark;

#define HEAP_BLOCK_COUNT 0x3000  /* gHeapBlocks' entries, gHeap's blocks (Sys_InitHeap) */

void Sys_InitHeap(void *start, s32 size, s32 align);
void *MainHeap_Alloc(u32 size);
void *MainHeap_AllocTop(u32 size);
u8 *MainHeap_MaxAlloc(u32 size);
void *MainHeap_GetAddr(void *handle);
void MainHeap_Free(void *handle);
void MainHeap_Compact(void);
void Heap_Init(Heap *heap, HeapBlock *blocks, s32 count, u32 start, u32 size, s32 align, s32 upward);
s32 Heap_AllocTopAligned(Heap *heap, u32 size);
s32 Heap_AllocTop(Heap *heap, u32 size, s32 align);
u32 Heap_MaxAlloc(Heap *heap, u32 size);
u32 Heap_GetAddr(Heap *heap, s32 handle);
s32 Heap_Free(Heap *heap, s32 handle);
u32 Heap_FreeSize(Heap *heap);
s32 plmemPullHandle(Heap *heap);
void plmemAppendBlockList(Heap *heap, s32 slot);
void plmemDeleteBlockList(Heap *heap, s32 slot);
s32 LinearHeap_Init(LinearHeap *heap, void *start, u32 size, s32 align);
void *LinearHeap_Alloc(LinearHeap *heap, u32 size, s32 fromTop);
s32 LinearHeap_GetMark(LinearHeap *heap, s32 side, LinearMark *mark);
void LinearHeap_Release(LinearHeap *heap, LinearMark *mark);
s32 plReport(const char *fmt, ...);
void Heap_Fill(void *dst, u8 value, s32 size);
void plMemmove(void *dst, void *src, s32 size);

#endif /* HEAP_H */

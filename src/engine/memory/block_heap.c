/* BOTH GAMES | engine > memory > block_heap.c */
/* A heap of blocks found by handle (plmem). Because callers keep handles, not addresses, plmemCompact can slide blocks
   together to close gaps. Start with plmemInit and plmemRegisterS. */
#include "plmem.h"

void plMemset(void *dst, u8 value, s32 size);
void plMemmove(void *dst, void *src, s32 size);
s32 plmemPullHandle(Heap *heap);
void plmemAppendBlockList(Heap *heap, s32 slot);
void plmemDeleteBlockList(Heap *heap, s32 slot);

/* plmemInit: memory allocator, set up.
   Sets up a block allocator over a memory range with a table of block records.
   Both games. */
// src: MH1 0x0018D940
void plmemInit(Heap *mem, HeapBlock *blocks, s32 count, u32 base, u32 size, s32 align, s32 upward) {
    mem->count = count;
    mem->blocks = blocks;
    mem->size = size;
    mem->upward = upward;
    mem->align = align;
    if (upward) {
        mem->base = ~(align - 1) & (base + align - 1);
    } else {
        mem->base = ~(align - 1) & (base + size);
    }
    mem->cur = mem->base;
    mem->used = 0;
    mem->reserved = 0;
    mem->first = HEAP_NONE;
    plMemset(blocks, 0, count * sizeof(HeapBlock));
}

/* plmemRegister: memory allocator, register.
   Reserves a block of the given size at the allocator's default alignment and returns its handle.
   Both games. */
// src: MH1 0x0018D9C0
s32 plmemRegister(Heap *mem, u32 size) {
    return plmemRegisterAlign(mem, size, mem->align);
}

/* plmemRegisterAlign: memory allocator, register align.
   Allocates size bytes where the next block goes (heap->cur): upward heaps place it at cur and move cur past it,
   aligned up to align; downward heaps place it below cur, aligned down, and move cur to it. The block is recorded in a
   new record and linked into the address list. Returns its handle (record index + 1), or 0 when size is 0, when the
   free space is not more than size + align, or when no record is free. match: the end of the new block is computed as a
   pointer, so that the addition has the address first.
   Both games. */
// src: MH2 0x00182760
// src: MH1 0x0018D9D0
s32 plmemRegisterAlign(Heap *heap, u32 size, s32 align) {
    s32 slot;

    if (plmemGetFreeSpace(heap) <= size + align) {
        return 0;
    }
    if (size == 0) {
        return 0;
    }
    slot = plmemPullHandle(heap);
    if (slot == HEAP_NONE) {
        return 0;
    }
    heap->blocks[slot].flags = 0;
    heap->blocks[slot].size = size;
    heap->blocks[slot].align = heap->align;
    if (heap->upward) {
        heap->blocks[slot].addr = heap->cur;
        heap->cur = HEAP_ALIGN((u32)((u8 *)heap->blocks[slot].addr + size), align);
    } else {
        heap->blocks[slot].addr = ~(align - 1) & (heap->cur - size);
        heap->cur = heap->blocks[slot].addr;
    }
    heap->used += size;
    plmemAppendBlockList(heap, slot);
    return slot + 1;
}

/* A block of size bytes in the first gap between blocks that holds it (upward heaps from the lowest address, downward
   ones from the highest), else after the last block (plmemRegister); returns its handle.
   Both games. */
// src: MH2 0x001828C0
s32 plmemRegisterS(Heap *heap, u32 size) {
    s32 slot;
    u32 need;
    HeapBlock *block;
    HeapBlock *blocks;
    HeapBlock *next;
    u32 addr;

    need = HEAP_ALIGN(size, heap->align);
    slot = plmemPullHandle(heap);
    if (slot == HEAP_NONE) {
        return 0;
    }
    if (heap->first == HEAP_NONE) {
        return plmemRegister(heap, size);
    }
    blocks = heap->blocks;
    block = &blocks[heap->first];
    if (heap->upward) {
        while (block->next != HEAP_NONE) {
            next = &blocks[block->next];
            addr = HEAP_ALIGN(block->addr + block->size, heap->align);
            if (need <= next->addr - addr) {
                heap->blocks[slot].flags = 0;
                heap->blocks[slot].size = size;
                heap->blocks[slot].align = heap->align;
                heap->blocks[slot].addr = addr;
                heap->used += size;
                plmemAppendBlockList(heap, slot);
                return slot + 1;
            }
            block = next;
        }
        addr = HEAP_ALIGN(block->addr + block->size, heap->align);
        if (need <= heap->cur - addr) {
            heap->blocks[slot].flags = 0;
            heap->blocks[slot].size = size;
            heap->blocks[slot].align = heap->align;
            heap->blocks[slot].addr = addr;
            heap->used += size;
            plmemAppendBlockList(heap, slot);
            return slot + 1;
        }
    } else {
        while (block->next != HEAP_NONE) {
            next = &blocks[block->next];
            if (need <= block->addr - HEAP_ALIGN(next->addr + next->size, heap->align)) {
                heap->blocks[slot].flags = 0;
                heap->blocks[slot].size = size;
                heap->blocks[slot].align = heap->align;
                heap->blocks[slot].addr = block->addr - need;
                heap->used += size;
                plmemAppendBlockList(heap, slot);
                return slot + 1;
            }
            block = next;
        }
        if (need <= block->addr - heap->cur) {
            heap->blocks[slot].flags = 0;
            heap->blocks[slot].size = size;
            heap->blocks[slot].align = heap->align;
            heap->blocks[slot].addr = block->addr - need;
            heap->used += size;
            plmemAppendBlockList(heap, slot);
            return slot + 1;
        }
    }
    return plmemRegister(heap, size);
}

/* plmemTemporaryUse: memory allocator, temporary use.
   Returns a scratch address for `size` bytes at the far end of the heap, without making a block; it compacts first
   when the free space is too small, and returns 0 when it still is.
   Both games. */
// src: MH1 0x0018DE50
u32 plmemTemporaryUse(Heap *mem, u32 size) {
    u32 need = ~(mem->align - 1) & (size + mem->align - 1);

    if (plmemGetFreeSpace(mem) < need) {
        plmemCompact(mem);
        need = ~(mem->align - 1) & (need + mem->align - 1);
        if (plmemGetFreeSpace(mem) < need) {
            return 0;
        }
    }
    if (mem->upward) {
        return mem->base + mem->size - need;
    }
    return mem->base - mem->size;
}

/* plmemRetrieve: memory allocator, retrieve.
   Returns the address of the block with the given handle, or 0 when the handle is invalid.
   Both games. */
// src: MH1 0x0018DF10
u32 plmemRetrieve(Heap *mem, s32 handle) {
    s32 i = handle - 1;
    if (i >= mem->count || handle == 0) {
        return 0;
    }
    return mem->blocks[i].addr;
}

/* plmemRelease: memory allocator, release.
   Frees the block with the given handle; returns 0 when the handle is invalid or the block is not in use.
   Both games. */
// src: MH1 0x0018DF50
s32 plmemRelease(Heap *mem, s32 handle) {
    u32 size;

    if (--handle >= mem->count) {
        return 0;
    }
    size = mem->blocks[handle].size;
    if (size == 0) {
        return 0;
    }
    mem->used -= size;
    mem->blocks[handle].size = 0;
    mem->blocks[handle].addr = 0;
    plmemDeleteBlockList(mem, handle);
    return 1;
}

/* plmemCompact: memory allocator, compact.
   Moves the blocks together (towards the start or the end of the heap), in address order; returns where the next block
   goes.
   Both games. */
// src: MH2 0x00182D70
u32 plmemCompact(Heap *heap) {
    HeapBlock *block;
    HeapBlock *following;
    u32 addr;

    if (heap->first == HEAP_NONE) {
        heap->cur = heap->base;
        return heap->cur;
    }
    block = heap->blocks + heap->first;
    if (heap->upward) {
        addr = HEAP_ALIGN(heap->base, heap->align);
        if (addr != block->addr) {
            plMemmove((u8 *)addr, (u8 *)block->addr, block->size);
            block->addr = addr;
        }
        while (block->next != HEAP_NONE) {
            following = heap->blocks + block->next;
            addr = HEAP_ALIGN(block->addr + block->size, heap->align);
            if (addr != following->addr) {
                plMemmove((u8 *)addr, (u8 *)following->addr, following->size);
                following->addr = addr;
            }
            block = following;
        }
        heap->cur = HEAP_ALIGN(block->addr + block->size, heap->align);
    } else {
        addr = ~(heap->align - 1) & (heap->base - block->size);
        if (addr != block->addr) {
            plMemmove((u8 *)addr, (u8 *)block->addr, block->size);
            block->addr = addr;
        }
        while (block->next != HEAP_NONE) {
            following = heap->blocks + block->next;
            addr = ~(heap->align - 1) & (block->addr - following->size);
            if (addr != following->addr) {
                plMemmove((u8 *)addr, (u8 *)following->addr, following->size);
                following->addr = addr;
            }
            block = following;
        }
        heap->cur = block->addr;
    }
    return heap->cur;
}

/* plmemGetFreeSpace: memory allocator, get free space.
   Returns the bytes still free in the allocator, counting up or down depending on its direction.
   Both games. */
// src: MH1 0x0018E1B0
u32 plmemGetFreeSpace(Heap *mem) {
    if (mem->upward) {
        return mem->base + mem->size - mem->cur - mem->reserved;
    }
    return mem->cur - (mem->base - mem->size) - mem->reserved;
}

/* plmemPullHandle: memory allocator, pull handle.
   Returns the index of the first unused block record, cleared, or the no-block value when all are in use.
   Both games. */
s32 plmemPullHandle(Heap *mem) {
    s32 i;

    for (i = 0; i < mem->count; i++) {
        if (mem->blocks[i].size == 0) {
            plMemset(&mem->blocks[i], 0, sizeof(HeapBlock));
            return i;
        }
    }
    return HEAP_NONE;
}

/* plmemAppendBlockList: memory allocator, append block list.
   Links block slot into the address-ordered list: in front of the first block above it (upward heaps) or below it
   (downward heaps). match: the two empty branches give the first test its own compare ahead of the loop's.
   Both games. */
// src: MH2 0x00183010
void plmemAppendBlockList(Heap *heap, s32 slot) {
    s32 next;
    HeapBlock *block;
    HeapBlock *neighbor;
    s32 prev;

    block = &heap->blocks[slot];
    next = heap->first;
    prev = HEAP_NONE;

    if (next == HEAP_NONE) {
        heap->first = slot;
        block->prev = HEAP_NONE;
        block->next = HEAP_NONE;
        return;
    }
    neighbor = &heap->blocks[next];
    if (heap->upward) {
        if (neighbor->addr > block->addr) {
        } else {
            while (neighbor->addr < block->addr) {
                prev = next;
                next = neighbor->next;
                if (next == HEAP_NONE) {
                    break;
                }
                neighbor = &heap->blocks[next];
            }
        }
    } else {
        if (block->addr > neighbor->addr) {
        } else {
            while (neighbor->addr > block->addr) {
                prev = next;
                next = neighbor->next;
                if (next == HEAP_NONE) {
                    break;
                }
                neighbor = &heap->blocks[next];
            }
        }
    }
    block->prev = prev;
    block->next = next;
    if (prev != HEAP_NONE) {
        neighbor = heap->blocks + prev;
        neighbor->next = slot;
    }
    if (next != HEAP_NONE) {
        neighbor = heap->blocks + next;
        neighbor->prev = slot;
    }
}

/* Returns the heap's block record array.
   Both games. */
static inline HeapBlock *Heap_Blocks(Heap *heap) {
    return heap->blocks;
}

/* Returns the block that follows the given one.
   Both games. */
static inline HeapBlock *Heap_NextOf(HeapBlock *blocks, HeapBlock *block) {
    return blocks + block->next;
}

/* plmemDeleteBlockList: memory allocator, delete block list.
   Unlinks block slot from the address list; when the list becomes empty, heap->cur goes back to base. match: the two
   static inline accessors above (the blocks of a heap, the next block of a block) give the game's registers and operand
   order.
   Both games. */
// src: MH2 0x00183140
void plmemDeleteBlockList(Heap *heap, s32 slot) {
    HeapBlock *blocks = Heap_Blocks(heap);
    HeapBlock *block = blocks + slot;
    HeapBlock *neighbor;

    if (block->prev != HEAP_NONE) {
        neighbor = blocks + block->prev;
        neighbor->next = block->next;
    } else {
        heap->first = block->next;
        if (heap->first == HEAP_NONE) {
            heap->cur = heap->base;
        }
    }
    if (block->next != HEAP_NONE) {
        blocks = heap->blocks;
        Heap_NextOf(blocks, block)->prev = block->prev;
    }
}

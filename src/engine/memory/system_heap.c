/* BOTH GAMES | engine > memory > system_heap.c */
/* The engine's system memory: one plmem heap the whole engine allocates from by handle. flPS2GetSystemMemoryHandle
   gives a handle (compacting the heap if it must), flPS2GetSystemBuffAdrs turns it into an address. */
#include "system.h"
#include "plmem.h"

s32 mflRegisterS(u32 size);
s32 mflRegister(u32 size);
u32 mflRetrieve(s32 handle);
s32 mflRelease(s32 handle);
u32 mflCompact(void);
void flPS2DmaTerminate(void);
void flPS2ClayRetouchMaterialTag(void);
void flCompact(void);

s32 flPS2GetSystemMemoryHandle(u32 size, s32 unused);
extern Heap sysmemmgr;              /* the game's block memory */
extern HeapBlock D_00282290[4096];     /* its slots */

/* Allocates from the bottom of the engine's linear heap. */
// src: MH1 0x0016F770
u32 flAllocMemory(u32 size) {
    return fmsAllocMemory(&flFMS, size, 0);
}

/* Marks the engine heap's bottom position. */
// src: MH1 0x0016F790
s32 flGetFrame(u32 *mark) {
    return fmsGetFrame(&flFMS, 0, mark);
}

/* Frees everything allocated from the engine heap since the mark. */
// src: MH1-SYM 0x0016F7B0
void flReleaseFrame(u32 *mark) {
    fmsReleaseFrame(&flFMS, mark);
}

/* NOT USED BY FILE 2: its own is in engine/not_sorted_yet/own1_f2.c. */
/* Allocates from the top of the engine's linear heap. */
// src: MH1 0x0016F7C0
u32 flAllocMemoryS(u32 size) {
    return fmsAllocMemory(&flFMS, size, 1);
}

/* Block memory with a retry: when it's full, wait for the GPU to let go of everything, compact, try again. */
s32 flPS2GetSystemMemoryHandle(u32 size, s32 unused) {
    s32 handle = mflRegisterS(size);
    if (handle == 0) {
        flCompact();
        handle = mflRegister(size);
    }
    return handle;
}

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Releases a block of movable system memory by handle. */
// src: MH1-SYM 0x0016F850
s32 flPS2ReleaseSystemMemory(s32 handle) {
    return mflRelease(handle);
}

/* Returns the address of a movable system memory block. */
// src: MH1-SYM 0x0016F860
u32 flPS2GetSystemBuffAdrs(s32 handle) {
    return mflRetrieve(handle);
}

/* Waits for the graphics DMA to finish, compacts the movable memory blocks, then fixes the render resources' DMA
   references. */
// src: MH1-SYM 0x0016F870
void flCompact(void) {
    flPS2DmaTerminate();
    mflCompact();
    flPS2ClayRetouchMaterialTag();
}

/* Sets up the system allocator over a memory range, with 4096 block records. */
void mflInit(u32 base, u32 size, s32 align) {
    plmemInit(&sysmemmgr, D_00282290, 4096, base, size, align, 1);
}

/* Takes a block of the given size from the system heap, in the first gap between blocks that holds it
   (plmemRegisterS), and returns its handle. */
s32 mflRegisterS(u32 size) {
    return plmemRegisterS(&sysmemmgr, size);
}

/* Takes a block of the given size from the system heap, at the end of the used area (plmemRegister), and returns
   its handle. */
s32 mflRegister(u32 size) {
    return plmemRegister(&sysmemmgr, size);
}

/* Takes temporary memory from the system allocator. */
u32 mflTemporaryUse(u32 size) {
    return plmemTemporaryUse(&sysmemmgr, size);
}

/* Returns the address of a block in the system allocator. */
u32 mflRetrieve(s32 handle) {
    return plmemRetrieve(&sysmemmgr, handle);
}

/* Frees a block of the system allocator. */
s32 mflRelease(s32 handle) {
    return plmemRelease(&sysmemmgr, handle);
}

/* Compacts the system heap and returns where its next block goes. */
u32 mflCompact(void) {
    return plmemCompact(&sysmemmgr);
}

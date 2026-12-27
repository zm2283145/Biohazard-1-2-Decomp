/* BOTH GAMES | engine > memory > system_heap.c */
/* The engine's system memory: one plmem heap the whole engine allocates from by handle. flPS2GetSystemMemoryHandle
   gives a handle (compacting the heap if it must), flPS2GetSystemBuffAdrs turns it into an address. */
#include "system.h"
#include "plmem.h"

s32 mflRegisterS(u32 size);
s32 mflRegister(u32 size);
u32 mflRetrieve(s32 handle);
#ifdef VERSION_F2
s32 release_system_block(s32 handle);
#define mflRelease release_system_block
#else
s32 mflRelease(s32 handle);
#endif
u32 mflCompact(void);
void flPS2DmaTerminate(void);
void flPS2ClayRetouchMaterialTag(void);
void flCompact(void);

s32 flPS2GetSystemMemoryHandle(u32 size, s32 unused);
extern Heap sysmemmgr;              /* the game's block memory */
extern HeapBlock D_00282290[4096];     /* its slots */

/* Allocates from the bottom of the engine's linear heap.
   Both games. */
// src: MH1 0x0016F770
u32 flAllocMemory(u32 size) {
    return fmsAllocMemory(&flFMS, size, 0);
}

/* flGetFrame: Capcom's low-level library, get frame.
   Marks the engine heap's bottom position.
   Both games. */
// src: MH1 0x0016F790
s32 flGetFrame(u32 *mark) {
    return fmsGetFrame(&flFMS, 0, mark);
}

/* flReleaseFrame: Capcom's low-level library, release frame.
   Frees everything allocated from the engine heap since the mark.
   Both games. */
// src: MH1-SYM 0x0016F7B0
void flReleaseFrame(u32 *mark) {
    fmsReleaseFrame(&flFMS, mark);
}

/* NOT USED BY FILE 2: its own is in engine/not_sorted_yet/own1_f2.c. */
/* Allocates from the top of the engine's linear heap.
   File 1 only. */
// src: MH1 0x0016F7C0
u32 flAllocMemoryS(u32 size) {
    return fmsAllocMemory(&flFMS, size, 1);
}

/* flPS2GetSystemMemoryHandle: Capcom's PS2 hardware code, get system memory handle.
   Block memory with a retry: when it's full, wait for the GPU to let go of everything, compact, try again.
   Both games. */
s32 flPS2GetSystemMemoryHandle(u32 size, s32 unused) {
    s32 handle = mflRegisterS(size);
    if (handle == 0) {
        flCompact();
        handle = mflRegister(size);
    }
    return handle;
}

/* flPS2ReleaseSystemMemory: Capcom's PS2 hardware code, release system memory.
   Releases a block of movable system memory by handle.
   File 1 only. */
// src: MH1-SYM 0x0016F850
s32 flPS2ReleaseSystemMemory(s32 handle) {
    return mflRelease(handle);
}

/* Returns the address of a movable system memory block.
   Both games. */
// src: MH1-SYM 0x0016F860
u32 flPS2GetSystemBuffAdrs(s32 handle) {
    return mflRetrieve(handle);
}

#ifdef VERSION_F2_PAL
extern s32 D_0024AC1C;       /* frames to wait before the next swap (dmaq.c, frame.c) */
#endif

/* flCompact: Capcom's low-level library, compact.
   Waits for the graphics DMA to finish, compacts the movable memory blocks, then fixes the render resources' DMA
   references.
   Both games. */
// src: MH1-SYM 0x0016F870
void flCompact(void) {
#ifdef VERSION_F2_PAL
    D_0024AC1C = 2;
#endif
    flPS2DmaTerminate();
    mflCompact();
    flPS2ClayRetouchMaterialTag();
}

/* mflInit: engine memory allocator, set up.
   Sets up the system allocator over a memory range, with 4096 block records.
   Both games. */
void mflInit(u32 base, u32 size, s32 align) {
    plmemInit(&sysmemmgr, D_00282290, 4096, base, size, align, 1);
}

/* Takes a block of the given size from the system heap, in the first gap between blocks that holds it
   (plmemRegisterS), and returns its handle.
   Both games. */
s32 mflRegisterS(u32 size) {
    return plmemRegisterS(&sysmemmgr, size);
}

/* mflRegister: engine memory allocator, register.
   Takes a block of the given size from the system heap, at the end of the used area (plmemRegister), and returns
   its handle.
   Both games. */
s32 mflRegister(u32 size) {
    return plmemRegister(&sysmemmgr, size);
}

/* mflTemporaryUse: engine memory allocator, temporary use.
   Takes temporary memory from the system allocator.
   Both games. */
u32 mflTemporaryUse(u32 size) {
    return plmemTemporaryUse(&sysmemmgr, size);
}

/* mflRetrieve: engine memory allocator, retrieve.
   Returns the address of a block in the system allocator.
   Both games. */
u32 mflRetrieve(s32 handle) {
    return plmemRetrieve(&sysmemmgr, handle);
}

/* mflRelease: engine memory allocator, release.
   Frees a block of the system allocator.
   File 1 only. */
#ifdef VERSION_F2
s32 release_system_block(s32 handle);
#define mflRelease release_system_block
#else
s32 mflRelease(s32 handle) {
    return plmemRelease(&sysmemmgr, handle);
}
#endif

/* mflCompact: engine memory allocator, compact.
   Compacts the system heap and returns where its next block goes.
   Both games. */
u32 mflCompact(void) {
    return plmemCompact(&sysmemmgr);
}

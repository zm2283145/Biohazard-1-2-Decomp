# Memory

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **memory**

**This folder:** Handing out memory.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [block_copy.c](block_copy.c)

| Function | What it does |
|---|---|
| `flPS2_Mem_move` | Copies count words from src to dst; count must be at least 1 |
| `flPS2_Mem_move16` | Copies count 16-byte blocks (count at least 1) from src to dst, one block per pass |
| `flPS2_Mem_move16_8A` | Copies count 16-byte blocks (count is at least 1), moving each as two doublewords |
| `flPS2_Mem_move32` | Copies count 32-byte blocks (count at least 1) from src to dst, one block per pass |
| `flPS2_Mem_move32_16A` | Copies count blocks of two 16-byte units from src to dst; count must be at least 1 |
| `flPS2_Fill_Mem` | Stores a 32-bit value into count consecutive words (count is at least 1) |
| `flMemset` | Fills size bytes at p with value |
| `flMemcpy` | Copies n bytes |

### [block_heap.c](block_heap.c)

| Function | What it does |
|---|---|
| `plmemInit` | Sets up a block allocator over a memory range with a table of block records |
| `plmemRegister` | Reserves a block of the given size at the allocator's default alignment and returns its handle |
| `plmemRegisterAlign` | Allocates size bytes where the next block goes (heap->cur): upward heaps place it at cur and move cur past it, aligned up to align; downward heaps place it ... |
| `plmemRegisterS` | A block of size bytes in the first gap between blocks that holds it (upward heaps from the lowest address, downward ones from the highest), else after the last ... |
| `plmemTemporaryUse` | Returns a scratch address for `size` bytes at the far end of the heap, without making a block; it compacts first when the free space is too small, and returns ... |
| `plmemRetrieve` | Returns the address of the block with the given handle, or 0 when the handle is invalid |
| `plmemRelease` | Frees the block with the given handle; returns 0 when the handle is invalid or the block is not in use |
| `plmemCompact` | Moves the blocks together (towards the start or the end of the heap), in address order; returns where the next block goes |
| `plmemGetFreeSpace` | Returns the bytes still free in the allocator, counting up or down depending on its direction |
| `plmemPullHandle` | Returns the index of the first unused block record, cleared, or the no-block value when all are in use |
| `plmemAppendBlockList` | Links block slot into the address-ordered list: in front of the first block above it (upward heaps) or below it (downward heaps) |
| `Heap_Blocks` | Returns the heap's block record array |
| `Heap_NextOf` | Returns the block that follows the given one |
| `plmemDeleteBlockList` | Unlinks block slot from the address list; when the list becomes empty, heap->cur goes back to base |

### [frame_memory.c](frame_memory.c)

| Function | What it does |
|---|---|
| `fmsInitialize` | Sets up heap over size bytes (rounded up to align) from start, both ends aligned to align, with nothing allocated |
| `fmsAllocMemory` | Takes size bytes (rounded up to the heap's alignment) from the bottom of a linear heap, or from its top when fromTop is set; returns 0 when it is full |
| `fmsGetFrame` | Records a heap's current position (the bottom or the top, by slot) in a mark |
| `fmsReleaseFrame` | Puts a heap's position back to a mark, freeing everything allocated since |

### [pl_memory.c](pl_memory.c)

| Function | What it does |
|---|---|
| `plReport` | Formats a message into plReportMessage and prints nothing; returns 1 |
| `plMemset` | Fills size bytes with a value |
| `plMemmove` | Copies size bytes from src to dst, safely when they overlap (the heap's own memmove): backwards when dst lies inside the source |

### [system_heap.c](system_heap.c)

| Function | What it does |
|---|---|
| `flAllocMemory` | Allocates from the bottom of the engine's linear heap |
| `flGetFrame` | Marks the engine heap's bottom position |
| `flReleaseFrame` | Frees everything allocated from the engine heap since the mark |
| `flAllocMemoryS` | Allocates from the top of the engine's linear heap |
| `flPS2GetSystemMemoryHandle` | Block memory with a retry: when it's full, wait for the GPU to let go of everything, compact, try again |
| `flPS2ReleaseSystemMemory` | Releases a block of movable system memory by handle |
| `flPS2GetSystemBuffAdrs` | Returns the address of a movable system memory block |
| `flCompact` | Waits for the graphics DMA to finish, compacts the movable memory blocks, then fixes the render resources' DMA references |
| `mflInit` | Sets up the system allocator over a memory range, with 4096 block records |
| `mflRegisterS` | Takes a block of the given size from the system heap, in the first gap between blocks that holds it (plmemRegisterS), and returns its handle |
| `mflRegister` | Takes a block of the given size from the system heap, at the end of the used area (plmemRegister), and returns its handle |
| `mflTemporaryUse` | Takes temporary memory from the system allocator |
| `mflRetrieve` | Returns the address of a block in the system allocator |
| `mflRelease` | Frees a block of the system allocator |
| `mflCompact` | Compacts the system heap and returns where its next block goes |

Made by `tools/signs.py`.

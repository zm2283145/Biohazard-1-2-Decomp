// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > initsys_0_GetSystemCallEntry.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/initsys.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define Copy Copy_kernel_wrapper_candidate_0011D468
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"

extern int *_SyscallEntry;

int Copy(void *dst, void *src, int size);

/* the kernel's handler of system call `number`, read from its table */
// src: DW4 src/sony/libkernl/initsys.c GetSystemCallEntry
void *GetSystemCallEntry(int number)  {
    void *entry;
    Copy(&entry, _SyscallEntry + number, 4);
    return entry;
}

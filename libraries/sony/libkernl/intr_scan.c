// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > intr_scan.c */
/* From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libkernl/intr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "sdk/libkernl/eekernel_4.h"
#include "sdk/libkernl/eeregs.h"
#include "sdk/libkernl/libkernl_internal_2.h"

/* An EE syscall leaf (`addiu $3,$zero,NUM; syscall 0`, the `jr $31; nop`
   from gcc's epilogue) that takes an argument and returns the kernel's $v0:
   syscall 91 is GetEntryAddress(num). */
// src: ICO sce/libkernl/intr.c GetEntryAddress
int GetEntryAddress(int num)  {
    __asm__ __volatile__("addiu $3, $0, 91\n\tsyscall 0" : : : "$3", "memory");
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > SetT2.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, CC0; its author also gave permission): src/sony/libkernl/timer.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"
#include "libc/string_3.h"
#define SR_EIE 0x10000
#define SR_EXL 0x2
#define SR_ERL 0x4

void SetT2(unsigned int addr, unsigned int value);

// src: DW4 src/sony/libkernl/timer.c SetT2
void SetT2(unsigned int addr, unsigned int value)  {
    unsigned int eie;
    unsigned int status;

    __asm__("mfc0 %0, $12" : "=r"(eie));
    eie &= SR_EIE;
    if (eie) {
        do {
            __asm__ volatile(".p2align 3\n"
                             "di\n"
                             "sync.p\n"
                             "mfc0 %0, $12" : "=r"(status));
        } while (status & SR_EIE);
    }
    __asm__ volatile("mfc0 %0, $12\n\tsync.p" : "=r"(status));
    status = ((status | SR_EXL | SR_ERL) ^ SR_EXL) | eie;
    __asm__("mtc0 %0, $12\n\tsync.p" : : "r"(status));
    *(unsigned int *)addr = value;
    __asm__(".set push\n\t.set noreorder\n\tmtc0 $31, $30\n\tsync.p\n\teret\n\t.set pop");
}

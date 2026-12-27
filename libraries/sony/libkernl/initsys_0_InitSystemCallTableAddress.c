// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libkernl > initsys_0_InitSystemCallTableAddress.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/initsys.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define kCopy D_0011D478
#define setup SetSyscall_kernel_wrapper_candidate_0011D638
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"
#define KSEG0_KERNEL ((int *)0x80000000)
#define KSEG0_KERNEL_END ((int *)0x80080000)
#define FIND_ADDRESS_SLOT_OFFSET 0x20c
#define COPY_SLOT_OFFSET 0x168

extern int *_SyscallEntry;

extern SyscallEntry SysEntry_initsys[2];

int kCopy(int *dst, int *src, unsigned int size);

int *kFindAddress(int *p, int *end, int value);

int *FindAddress(int *p, int *end, void *value);

void setup(int number, void *handler);

#ifndef VERSION_F2
extern unsigned char copy_whole_words_for_kernel_syscall_table_discovery[];
#endif

#ifndef VERSION_F2
SyscallEntry SysEntry_initsys[2] = {
    { 131, (void *)kFindAddress },
    { 90, (void *)copy_whole_words_for_kernel_syscall_table_discovery },
};
#endif

#ifndef VERSION_F2
int *_SyscallEntry __attribute__((aligned(8))) = 0;
#endif

/* Finds the system call table: the one place where kFindAddress and kCopy sit at their own slots. */
// src: DW4 src/sony/libkernl/initsys.c InitSystemCallTableAddress
void InitSystemCallTableAddress(void)  {
    int *find;
    int *copy;
    unsigned int find_table;
    unsigned int copy_table;
    setup(SysEntry_initsys[0].number, SysEntry_initsys[0].handler);
    setup(SysEntry_initsys[1].number, SysEntry_initsys[1].handler);
    find = FindAddress(KSEG0_KERNEL, KSEG0_KERNEL_END, kFindAddress);
    copy = FindAddress(KSEG0_KERNEL, KSEG0_KERNEL_END, kCopy);
    find_table = (unsigned int)find - FIND_ADDRESS_SLOT_OFFSET;
    copy_table = (unsigned int)copy - COPY_SLOT_OFFSET;
    while (find_table != copy_table) {
        if (find_table < copy_table) {
            find = FindAddress(find + 1, KSEG0_KERNEL_END, kFindAddress);
            find_table = (unsigned int)find - FIND_ADDRESS_SLOT_OFFSET;
        } else {
            copy = FindAddress(copy + 1, KSEG0_KERNEL_END, kCopy);
            copy_table = (unsigned int)copy - COPY_SLOT_OFFSET;
        }
    }
    _SyscallEntry = (int *)find_table;
}

void setup(int number, void *handler);

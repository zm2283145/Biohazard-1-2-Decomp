// cc: ee-gcc2.9-991111-01 -O2 -G0 -DSKIP_ASM -fdata-sections
/* FILE 2 ONLY | libraries > sony > libkernl > libkernl_f2.c */
/* From Digital Devil Saga's decomp (Megami-Decomps/dds-decomp, used with the owner's permission): src/dds1/sdk/libkernl.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define setup SetSyscall_kernel_wrapper_candidate_0011D638
#define systemCallEntryPairs SysEntry_initsys
#define systemCallTable _SyscallEntry
#include "sdk/sdk_libkernl.h"

u32 *_SyscallEntry __attribute__((aligned(8))) = 0;

/* Copies count bytes as whole words; returns 0. */
// src: DDS src/dds1/sdk/libkernl.c kCopy
s32 kCopy(u32 *dst, const u32 *src, u32 count)  {
    u32 i;

    count >>= 2;
    for (i = 0; i < count; i++) {
        *dst++ = *src++;
    }
    return 0;
}

u32 *kFindAddress(u32 *start, const u32 *end, u32 instruction);

extern u32 *systemCallTable ;

typedef struct {
    u32 index;
    void (*entry)(void);
} kernelEntryPair_t;

extern kernelEntryPair_t systemCallEntryPairs[2];

extern void setup(u32 index, void *entry);

extern u32 *FindAddress(u32 *start, const u32 *end, u32 instruction);

/* Outbreak's GetSystemCallTableEntry looks for the kCopy copy beside it (copy_whole_words_for_kernel_syscall_table_discovery), not the TLB one */
extern s32 kCopy_syscalls(u32 *dst, const u32 *src, u32 count) __asm__("copy_whole_words_for_kernel_syscall_table_discovery");

/* InitSystemCallTableAddress in Outbreak: finds the kernel's system call table by the addresses of two calls it has
   just installed, and keeps it in _SyscallEntry. */
// src: DDS src/dds1/sdk/libkernl.c GetSystemCallTableEntry
void GetSystemCallTableEntry(void) __asm__("InitSystemCallTableAddress");

void GetSystemCallTableEntry(void)  {
    u32 *searchEntry;
    u32 *copyEntry;
    u32 *searchBase;
    u32 *copyBase;

    setup(systemCallEntryPairs[0].index, systemCallEntryPairs[0].entry);
    setup(systemCallEntryPairs[1].index, systemCallEntryPairs[1].entry);
    searchEntry = FindAddress((u32 *)0x80000000, (u32 *)0x80080000,
                              EE_ADDR(kFindAddress));
    copyEntry = FindAddress((u32 *)0x80000000, (u32 *)0x80080000,
                            EE_ADDR(kCopy_syscalls));
    searchBase = searchEntry - 0x83;
    copyBase = copyEntry - 0x5A;
    while (searchBase != copyBase) {
        if (searchBase < copyBase) {
            searchEntry = FindAddress(searchEntry + 1, (u32 *)0x80080000,
                                      EE_ADDR(kFindAddress));
            searchBase = searchEntry - 0x83;
        } else {
            copyEntry = FindAddress(copyEntry + 1, (u32 *)0x80080000,
                                    EE_ADDR(kCopy_syscalls));
            copyBase = copyEntry - 0x5A;
        }
    }
    systemCallTable = searchBase;
}

void copy_whole_words_for_kernel_syscall_table_discovery();
unsigned int __tbl_SysEntry_initsys_f2[4] __asm__("SysEntry_initsys") __attribute__((section(".data.SysEntry_initsys"))) = {
    0x00000083U, (unsigned int)&kFindAddress, 0x0000005AU, (unsigned int)&copy_whole_words_for_kernel_syscall_table_discovery,
};

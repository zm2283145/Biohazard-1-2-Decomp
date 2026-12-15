// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > tlbfunc_8.c */
/* From Guilty Gear X's decomp (devin-thomas/guilty-gear-x, CC0): libs/sony-sdk/src/libkernl/tlbfunc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#include "sdk/libkernl/eekernel_2.h"
#include "sdk/libkernl/libkernl_internal.h"

int _SetTLBEntry(unsigned int index, unsigned int pagemask, unsigned int hi, unsigned int lo0, unsigned int lo1);

typedef struct {
    unsigned int pagemask;
    unsigned int hi;
    unsigned int lo0;
    unsigned int lo1;
} TLBEntry;

typedef struct {
    int nkernel;
    int ndefault;
    int nextended;
    int wired;
    TLBEntry *kernel;
    TLBEntry *def;
    TLBEntry *extended;
} TLBInfoRec;

extern TLBInfoRec TLBInfo;

extern char D_0021A850[];

extern char D_0021A8A0[];

extern char D_0021A8B8[];

extern char D_0021A888[];

// src: GGX libs/sony-sdk/src/libkernl/tlbfunc.c InitTLB32MB
int InitTLB32MB(void)  {
    register int i __asm__("$25");
    TLBEntry *e;
    int n;
    int j;

    kprintf(D_0021A850 /* "# TLB spad=0 kernel=1:%d default=%d:%d extended=%d:%d\n" */, TLBInfo.nkernel - 1, TLBInfo.nkernel,
            TLBInfo.nkernel + TLBInfo.ndefault - 1, TLBInfo.nkernel + TLBInfo.ndefault,
            TLBInfo.nkernel + TLBInfo.ndefault + TLBInfo.nextended - 1);
    __asm__ __volatile__("mtc0 $0, $6\n\tsync.p");
    n = TLBInfo.nkernel;
    i = 0;
    if (n > 48) {
        kprintf(D_0021A888 /* "# TLB over flow (1)" */);
        Exit(1);
    }
    for (e = TLBInfo.kernel; i < n; i++, e++) {
        _SetTLBEntry(i, e->pagemask, e->hi, e->lo0, e->lo1);
    }
    n = i + TLBInfo.ndefault;
    if (n > 48) {
        kprintf(D_0021A8A0 /* "# TLB over flow (2)" */);
        Exit(1);
    }
    for (e = TLBInfo.def; i < n; i++, e++) {
        _SetTLBEntry(i, e->pagemask, e->hi, e->lo0, e->lo1);
    }
    TLBInfo.wired = i;
    __asm__ __volatile__("mtc0 %0, $6\n\tsync.p" : : "r"(i));
    if (TLBInfo.nextended > 0) {
        n = i + TLBInfo.nextended;
        if (n > 48) {
            kprintf(D_0021A8B8 /* "# TLB over flow (3)" */);
            Exit(1);
        }
        for (e = TLBInfo.extended; i < n; i++, e++) {
            _SetTLBEntry(i, e->pagemask, e->hi, e->lo0, e->lo1);
        }
    }
    for (j = i; j < 48; j++) {
        _SetTLBEntry(j, 0, 0xE0000000 + j * 0x2000, 0, 0);
    }
    return i;
}

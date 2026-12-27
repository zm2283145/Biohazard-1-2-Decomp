// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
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

extern unsigned char D_001FE000[];
#ifdef VERSION_F2
extern unsigned char f2_D_001FE000[];

extern unsigned char f2_func_00100000[];
#else
extern unsigned char func_00100000[];

extern unsigned int htci_err_obj[];
#endif

unsigned int D_001EC748[52] = {
    0x00000000U, 0x70000000U, 0x80000007U, 0x00000007U, 0x00006000U, 0xFFFF8000U, 0x00001E1FU, 0x00001F1FU,
    0x00000000U, 0x10000000U, 0x00400017U, 0x00400053U, 0x00000000U, 0x10002000U, 0x00400097U, 0x004000D7U,
    0x00000000U, 0x10004000U, 0x00400117U, 0x00400157U, 0x00000000U, 0x10006000U, 0x00400197U, 0x004001D7U,
    0x00000000U, 0x10008000U, 0x00400217U, 0x00400257U, 0x00000000U, 0x1000A000U, 0x00400297U, 0x004002D7U,
    0x00000000U, 0x1000C000U, 0x00400313U, 0x00400357U, 0x00000000U, 0x1000E000U, 0x00400397U, 0x004003D7U,
    0x0001E000U, 0x11000000U, 0x00440017U, 0x00440415U, 0x0001E000U, 0x12000000U, 0x00480017U, 0x00480415U,
    0x01FFE000U, 0x1E000000U, 0x00780017U, 0x007C0017U,
};

#ifdef VERSION_F2
unsigned int D_001EC818[72] = {
    0x0007E000U, 0x00080000U, 0x0000201FU, 0x0000301FU, 0x0007E000U, (unsigned int)f2_func_00100000,
    0x0000401FU, 0x0000501FU, 0x0007E000U, 0x00180000U, 0x0000601FU, 0x0000701FU,
    (unsigned int)f2_D_001FE000, (unsigned int)D_001FE000, 0x0000801FU, 0x0000C01FU,
    (unsigned int)f2_D_001FE000, 0x00400000U, 0x0001001FU, 0x0001401FU, (unsigned int)f2_D_001FE000,
    0x00600000U, 0x0001801FU, 0x0001C01FU, 0x007FE000U, 0x00800000U, 0x0002001FU, 0x0003001FU, 0x007FE000U,
    0x01000000U, 0x0004001FU, 0x0005001FU, 0x007FE000U, 0x01800000U, 0x0006001FU, 0x0007001FU, 0x0007E000U,
    0x20080000U, 0x00002017U, 0x00003017U, 0x0007E000U, 0x20100000U, 0x00004017U, 0x00005017U, 0x0007E000U,
    0x20180000U, 0x00006017U, 0x00007017U, (unsigned int)f2_D_001FE000, 0x20200000U, 0x00008017U,
    0x0000C017U, (unsigned int)f2_D_001FE000, 0x20400000U, 0x00010017U, 0x00014017U,
    (unsigned int)f2_D_001FE000, 0x20600000U, 0x00018017U, 0x0001C017U, 0x007FE000U, 0x20800000U,
    0x00020017U, 0x00030017U, 0x007FE000U, 0x21000000U, 0x00040017U, 0x00050017U, 0x007FE000U, 0x21800000U,
    0x00060017U, 0x00070017U,
};

unsigned int D_001EC938[32] = {
    0x0007E000U, 0x30100000U, 0x0000403FU, 0x0000503FU, 0x0007E000U, 0x30180000U, 0x0000603FU, 0x0000703FU,
    (unsigned int)f2_D_001FE000, 0x30200000U, 0x0000803FU, 0x0000C03FU, (unsigned int)f2_D_001FE000,
    0x30400000U, 0x0001003FU, 0x0001403FU, (unsigned int)f2_D_001FE000, 0x30600000U, 0x0001803FU,
    0x0001C03FU, 0x007FE000U, 0x30800000U, 0x0002003FU, 0x0003003FU, 0x007FE000U, 0x31000000U, 0x0004003FU,
    0x0005003FU, 0x007FE000U, 0x31800000U, 0x0006003FU, 0x0007003FU,
};
#else
unsigned int D_001EC818[72] = {
    0x0007E000U, 0x00080000U, 0x0000201FU, 0x0000301FU, 0x0007E000U, (unsigned int)func_00100000,
    0x0000401FU, 0x0000501FU, 0x0007E000U, 0x00180000U, 0x0000601FU, 0x0000701FU, (unsigned int)D_001FE000,
    (unsigned int)htci_err_obj, 0x0000801FU, 0x0000C01FU, (unsigned int)D_001FE000, 0x00400000U,
    0x0001001FU, 0x0001401FU, (unsigned int)D_001FE000, 0x00600000U, 0x0001801FU, 0x0001C01FU, 0x007FE000U,
    0x00800000U, 0x0002001FU, 0x0003001FU, 0x007FE000U, 0x01000000U, 0x0004001FU, 0x0005001FU, 0x007FE000U,
    0x01800000U, 0x0006001FU, 0x0007001FU, 0x0007E000U, 0x20080000U, 0x00002017U, 0x00003017U, 0x0007E000U,
    0x20100000U, 0x00004017U, 0x00005017U, 0x0007E000U, 0x20180000U, 0x00006017U, 0x00007017U,
    (unsigned int)D_001FE000, 0x20200000U, 0x00008017U, 0x0000C017U, (unsigned int)D_001FE000, 0x20400000U,
    0x00010017U, 0x00014017U, (unsigned int)D_001FE000, 0x20600000U, 0x00018017U, 0x0001C017U, 0x007FE000U,
    0x20800000U, 0x00020017U, 0x00030017U, 0x007FE000U, 0x21000000U, 0x00040017U, 0x00050017U, 0x007FE000U,
    0x21800000U, 0x00060017U, 0x00070017U,
};

unsigned int D_001EC938[32] = {
    0x0007E000U, 0x30100000U, 0x0000403FU, 0x0000503FU, 0x0007E000U, 0x30180000U, 0x0000603FU, 0x0000703FU,
    (unsigned int)D_001FE000, 0x30200000U, 0x0000803FU, 0x0000C03FU, (unsigned int)D_001FE000, 0x30400000U,
    0x0001003FU, 0x0001403FU, (unsigned int)D_001FE000, 0x30600000U, 0x0001803FU, 0x0001C03FU, 0x007FE000U,
    0x30800000U, 0x0002003FU, 0x0003003FU, 0x007FE000U, 0x31000000U, 0x0004003FU, 0x0005003FU, 0x007FE000U,
    0x31800000U, 0x0006003FU, 0x0007003FU,
};
#endif

TLBInfoRec TLBInfo = {
    13, 18, 8, 0, (TLBEntry *)D_001EC748, (TLBEntry *)D_001EC818, (TLBEntry *)D_001EC938,
};

char D_0021A850[56] = "# TLB spad=0 kernel=1:%d default=%d:%d extended=%d:%d\n";

char D_0021A888[24] = "# TLB over flow (1)";

char D_0021A8A0[24] = "# TLB over flow (2)";

char D_0021A8B8[24] = "# TLB over flow (3)";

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

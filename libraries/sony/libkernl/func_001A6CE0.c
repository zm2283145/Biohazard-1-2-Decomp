// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libkernl > func_001A6CE0.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libkernel/func_001A6CE0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_005CBBC0 tlbsrc
#define D_005CBF38 _kExecArg
#define func_0019B3A0 FlushCache
#define func_001A6CC0 GetEntryAddress
#define func_001A6CD0 setup
#define func_001A6CE0 InitTLBFunctions

extern struct Pair { int reg; int value; };
unsigned int D_005CBBC0[204] = {
    0x3C028007, 0x0000282D, 0x24435300, 0x00000000, 0x8C620000, 0x14820003,
    0x24A50001, 0x03E00008, 0x8C620004, 0x2CA20006, 0x1440FFF9, 0x24630008,
    0x03E00008, 0x0000102D, 0x00051602, 0x304300F0, 0x24020030, 0x10620014,
    0x2C620031, 0x10400009, 0x24020010, 0x1062000E, 0x2C620011, 0x1040000A,
    0x24020020, 0x1060000C, 0x2402FFFF, 0x10000014, 0x00000000, 0x24020050,
    0x10620005, 0x2C620051, 0x10400003, 0x24020040, 0x10620003, 0x00000000,
    0x03E00008, 0x2402FFFF, 0x40842800, 0x40855000, 0x40861000, 0x40871800,
    0x0000040F, 0x42000006, 0x0000040F, 0x42000008, 0x0000040F, 0x40020000,
    0x03E00008, 0x00000000, 0x2C820030, 0x1040000B, 0x2402FFFF, 0x40840000,
    0x40852800, 0x40865000, 0x40871000, 0x40881800, 0x0000040F, 0x42000002,
    0x0000040F, 0x03E00008, 0x0080102D, 0x03E00008, 0x00000000, 0x00000000,
    0x2C820030, 0x14400003, 0x00000000, 0x03E00008, 0x2402FFFF, 0x40840000,
    0x0000040F, 0x42000001, 0x0000040F, 0x40022800, 0xACA20000, 0x40035000,
    0xACC30000, 0x40021000, 0xACE20000, 0x40031800, 0xAD030000, 0x03E00008,
    0x0080102D, 0x00000000, 0x40845000, 0x0000040F, 0x42000008, 0x0000040F,
    0x40040000, 0x04810003, 0x00000000, 0x10000009, 0x2404FFFF, 0x42000001,
    0x0000040F, 0x40022800, 0xACA20000, 0x40031000, 0xACC30000, 0x40021800,
    0xACE20000, 0x03E00008, 0x0080102D, 0x00000000, 0x27BDFFD0, 0xFFB00010,
    0x0080802D, 0x32020FFF, 0x14400007, 0xFFBF0020, 0x3C02000F, 0x2603FFFF,
    0x3442FFFE, 0x0043102B, 0x14400003, 0x3C047000, 0x1000003B, 0x2402FFFF,
    0x03A0282D, 0x34844000, 0x37A60004, 0x0C01D456, 0x37A70008, 0x0040282D,
    0x04A10009, 0x00000000, 0x12000031, 0x0000102D, 0x40053000, 0x24A20001,
    0x40823000, 0x0000040F, 0x10000013, 0x00000000, 0x16000011, 0x24A2FFFF,
    0x3C03E001, 0x00021340, 0x00433021, 0x40023000, 0x2442FFFF, 0x40823000,
    0x40850000, 0x40802800, 0x40865000, 0x40801000, 0x40801800, 0x0000040F,
    0x42000002, 0x0000040F, 0x10000019, 0x0000102D, 0x3C02FFFF, 0x26041000,
    0x3442F000, 0x3C067000, 0x00822024, 0xAFA00000, 0x02021024, 0x00042182,
    0x00021182, 0x3484001F, 0x3442001F, 0x34C64000, 0xAFA20004, 0xAFA40008,
    0x40850000, 0x0000182D, 0x40832800, 0x40865000, 0x40821000, 0x40841800,
    0x0000040F, 0x42000002, 0x0000040F, 0x00A0102D, 0xDFBF0020, 0xDFB00010,
    0x03E00008, 0x27BD0030, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000055, 0x80075038, 0x00000056, 0x800750C8, 0x00000057, 0x80075108,
    0x00000058, 0x80075158, 0x00000059, 0x800751A8, 0x00000003, 0x80075330,
};
extern int D_005CBF38;
extern void func_001A6CD0(int, int);
extern void Copy_kernel_wrapper_candidate_0011CBE0(unsigned int, void *, int);
extern void func_0019B3A0(int);
extern int func_001A6CC0(int);

extern unsigned char kCopy[];

int _kExecArg = 0;

#ifdef VERSION_F2
struct Pair D_001EC708[8] = {
    { 90, (int)kCopy },
    { 91, -2147004416 },
    { 84, 0x11D100 },
    { 85, 0 },
    { 86, 0 },
    { 87, 0 },
    { 88, 0 },
    { 89, 0 },
};
#else
struct Pair D_001EC708[8] = {
    { 90, (int)kCopy },
    { 91, -2147004416 },
    { 84, 0x11D180 },
    { 85, 0 },
    { 86, 0 },
    { 87, 0 },
    { 88, 0 },
    { 89, 0 },
};
#endif

// src: PES6 src/overlays/ntgui2eu/sdk/libkernel/func_001A6CE0.c func_001A6CE0
void func_001A6CE0(void) {
    unsigned int i = 3;
    struct Pair *base = D_001EC708;
    struct Pair *p;
    func_001A6CD0(base[0].reg, base[0].value);
    Copy_kernel_wrapper_candidate_0011CBE0(0x80075000U, D_005CBBC0, 0x330);
    func_0019B3A0(0);
    func_0019B3A0(2);
    func_001A6CD0(base[1].reg, base[1].value);
    func_001A6CD0(base[2].reg, base[2].value);
    p = base + 3;
    do {
        int v = func_001A6CC0(p->reg);
        i++;
        func_001A6CD0(p->reg, v);
        p++;
    } while (i < 8);
    D_005CBF38 = func_001A6CC0(3);
}

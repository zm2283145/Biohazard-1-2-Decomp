// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libnetcnfif > copy in netwk > sceNetcnfifSetup.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/func_0027C328.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define D_0048B374 ginit
#define D_00504080 D_006B9780
typedef struct { char pad[0x24]; void* serve; char pad2[0x14]; } Cd27C328;
extern Cd27C328 D_00504080;
extern int D_0048B374;
extern int sceSifBindRpc(Cd27C328* cd, unsigned int id, int mode);
extern int sceSifCheckStatRpc(Cd27C328* cd);
// src: SYPHON src/lib/func_0027C328.c sceNetcnfifSetup
int sceNetcnfifSetup(void) {
    int i;
    if (D_0048B374) return 0;
    while (1) {
        if (sceSifBindRpc(&D_00504080, 0x80001101, 1) < 0) return -1;
        while (sceSifCheckStatRpc(&D_00504080));
        if (D_00504080.serve != 0) break;
        i = 0x10000;
        do { i--; __asm__ volatile ("nop"); __asm__ volatile ("nop"); __asm__ volatile ("nop"); __asm__ volatile ("nop"); } while (i != -1);
    }
    D_0048B374 = 1;
    return 0;
}

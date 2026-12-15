// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libpad2 > libpad2_26B838.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libdbc/libdbc_26B838.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_004FBB88 pad2_info
typedef struct { int f0; int f4; int f8; int fc; char pad[0x334 - 0x10]; } E26B838;
extern E26B838 D_004FBB88[];
extern int sceDbcGetDepNumber(int port);

// src: SYPHON src/lib/libdbc/libdbc_26B838.c scePad2LinkDriver
int scePad2LinkDriver(int port) {
    int n = sceDbcGetDepNumber(port);
    if (n < 0) return n;
    D_004FBB88[port].fc = n;
    D_004FBB88[port].f4 = 1;
    return n;
}

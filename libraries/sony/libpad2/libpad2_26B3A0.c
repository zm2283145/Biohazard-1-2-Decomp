// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libpad2 > libpad2_26B3A0.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libdbc/libdbc_26B3A0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_004FBB88 pad2_info
typedef struct { int f0; int f4; int f8; int fc; char pad[0x334 - 0x10]; } E26B3A0;
extern E26B3A0 D_004FBB88[];
extern int sceDbcDeleteSocket(int port);

// src: SYPHON src/lib/libdbc/libdbc_26B3A0.c scePad2DeleteSocket
int scePad2DeleteSocket(int port) {
    int r = sceDbcDeleteSocket(port);
    if (r >= 0) {
        int off = port * sizeof(E26B3A0);
        ((E26B3A0*)(off + (int)D_004FBB88))->f0 = 0;
        D_004FBB88[port].f4 = 0;
        D_004FBB88[port].fc = 0;
        return 1;
    }
    return r;
}

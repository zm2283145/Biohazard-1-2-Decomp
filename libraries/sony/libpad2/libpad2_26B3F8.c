// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libpad2 > libpad2_26B3F8.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libdbc/libdbc_26B3F8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_004FBB88 pad2_info
typedef struct { unsigned char b0, b1, b2, b3; int f4; char pad[0x14]; unsigned char name[0x20]; } R26B3F8;
typedef struct { int f0; int f4; char pad[0xC]; unsigned char f14[0x334 - 0x14]; } E26B3F8;
extern E26B3F8 D_004FBB88[];
extern void* memcpy(void* d, const void* s, unsigned int n);
extern int scePad2LinkDriver(int port);
extern R26B3F8* scePad2GetSide(int port);
extern void scePad2SetButtonOrder(unsigned char* p, unsigned char* q);

// src: SYPHON src/lib/libdbc/libdbc_26B3F8.c scePad2Read
int scePad2Read(int port, unsigned char* dst) {
    R26B3F8* r;
    if (D_004FBB88[port].f0 == 0) return -1;
    if (D_004FBB88[port].f4 == 0) {
        if (scePad2LinkDriver(port) < 0) return -1;
    }
    r = scePad2GetSide(port);
    if (r->b2 && r->name) {
        memcpy(dst, r->name, r->b2);
        scePad2SetButtonOrder(r->name + r->b2, D_004FBB88[port].f14);
    }
    if (r->f4 == 0) return -1;
    return r->b2;
}

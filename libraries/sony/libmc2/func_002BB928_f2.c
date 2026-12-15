// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > func_002BB928_f2.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/func_002BB928.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define D_00518A08 D_0027D048
#define _sceMcCoreChangeSocketTypeDbc2Mc func_00188758
typedef struct { int used; int id; char pad[0x1C]; } SBB928;  /* Outbreak's socket entry is 0x24 bytes (the donor's 0x1C) */
extern SBB928 D_00518A08[];

/* Returns the entry of a socket, or -1. */
// src: SYPHON src/lib/func_002BB928.c _sceMcCoreChangeSocketTypeDbc2Mc (with Outbreak's socket entry size)
int _sceMcCoreChangeSocketTypeDbc2Mc(int id) {
    int i;
    for (i = 0; i < 2; i++)
        if (D_00518A08[i].used && D_00518A08[i].id == id) return i;
    return -1;
}

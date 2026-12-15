// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002BAB88_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BAB88.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
typedef struct { int w[0x61]; } S2BAB88;
extern S2BAB88 D_00211F98[];
extern char D_0026D5C0[];
extern void *memset(void *, int, unsigned int);
extern int _sceMcCoreWritePage(int, char *, int, int);

/* Writes the card's superblock to page 0. */
// src: SYPHON src/lib/func_002BAB88.c _sceMcpWriteSysInfo
int _sceMcpWriteSysInfo(int idx) {
    memset(D_0026D5C0, 0xFF, 0x800);
    *(S2BAB88 *)D_0026D5C0 = D_00211F98[idx];
    return _sceMcCoreWritePage(idx, D_0026D5C0, 0, 1) != 0;
}

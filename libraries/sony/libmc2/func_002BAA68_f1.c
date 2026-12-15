// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002BAA68_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BAA68.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
typedef struct { int w[0x61]; } S2BAA68;
extern S2BAA68 D_00211F98[];
extern char D_0026D5C0[];
extern int _sceMcCoreReadPage2(int, char *, int, int, int);

/* Reads the card's superblock from page 0. */
// src: SYPHON src/lib/func_002BAA68.c _sceMcpReadSysInfo
int _sceMcpReadSysInfo(int idx) {
    if (!_sceMcCoreReadPage2(idx, D_0026D5C0, 0, 1, 0)) return 0;
    D_00211F98[idx] = *(S2BAA68 *)D_0026D5C0;
    return 1;
}

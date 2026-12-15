// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > func_002BAB88_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BAB88.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define D_0048BD90 D_00216018
#define D_00518200 D_0027C840
#define _sceMcCoreWritePage func_00188138
#define _sceMcpWriteSysInfo func_00186CA8
typedef struct { int w[0x61]; } S2BAB88;
extern S2BAB88 D_0048BD90[];
extern char D_00518200[];
extern void *memset(void *, int, unsigned int);
extern int _sceMcCoreWritePage(int, char *, int, int);

/* Writes the card's superblock to page 0. */
// src: SYPHON src/lib/func_002BAB88.c _sceMcpWriteSysInfo
int _sceMcpWriteSysInfo(int idx) {
    memset(D_00518200, 0xFF, 0x800);
    *(S2BAB88 *)D_00518200 = D_0048BD90[idx];
    return _sceMcCoreWritePage(idx, D_00518200, 0, 1) != 0;
}

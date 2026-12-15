// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > func_002BAA68_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BAA68.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define D_0048BD90 D_00216018
#define D_00518200 D_0027C840
#define _sceMcCoreReadPage2 func_00187F80
#define _sceMcpReadSysInfo func_00186B90
typedef struct { int w[0x61]; } S2BAA68;
extern S2BAA68 D_0048BD90[];
extern char D_00518200[];
extern int _sceMcCoreReadPage2(int, char *, int, int, int);

/* Reads the card's superblock from page 0. */
// src: SYPHON src/lib/func_002BAA68.c _sceMcpReadSysInfo
int _sceMcpReadSysInfo(int idx) {
    if (!_sceMcCoreReadPage2(idx, D_00518200, 0, 1, 0)) return 0;
    D_0048BD90[idx] = *(S2BAA68 *)D_00518200;
    return 1;
}

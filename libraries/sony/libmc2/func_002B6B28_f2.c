// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > func_002B6B28_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B6B28.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define D_00512C88 D_002772C8
#define _sceMcFatFlushFatCache func_001829E0
#define func_002BAD00 func_00186E08
typedef struct { int buf[0x100]; int buf2[0x100]; int f800; int f804; char cwd[0x8C]; int f894; } MC2Cache;
extern MC2Cache D_00512C88[];
extern int func_002BAD00(int, void *, int, int);

/* Writes the cached FAT cluster back when it has changed; returns 0 when the write fails. */
// src: SYPHON src/lib/func_002B6B28.c _sceMcFatFlushFatCache
int _sceMcFatFlushFatCache(int idx) {
    if (D_00512C88[idx].f800 > 0 && D_00512C88[idx].f894 == 1) {
        if (!func_002BAD00(idx, D_00512C88[idx].buf2, D_00512C88[idx].f800, 1)) return 0;
    }
    D_00512C88[idx].f894 = 0;
    return 1;
}

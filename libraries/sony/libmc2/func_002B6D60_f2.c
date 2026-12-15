// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > func_002B6D60_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B6D60.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */

#define D_00512C88 D_002772C8
#define _sceMcFatFlushFatCache func_001829E0
#define _sceMcFatWriteFatData func_00182C38
#define func_002B6A00 func_001828C0
#define func_002BACB8 func_00186DC8

typedef struct { int buf[0x100]; int buf2[0x100]; int f800; int f804; char cwd[0x8C]; int f894; } MC2Cache;

extern MC2Cache D_00512C88[];

extern int func_002B6A00(int, int, int *);

extern int _sceMcFatFlushFatCache(int idx);

extern int func_002BACB8(int, void *, int, int);

/* Changes one FAT entry in the FAT cluster cache; returns 1, or 0 on an error. */
// src: SYPHON src/lib/func_002B6D60.c _sceMcFatWriteFatData
int _sceMcFatWriteFatData(int idx, int n, int val, int *err)  {
    int lo = n % 256;
    int sec = func_002B6A00(idx, n, err);
    if (*err) return 0;
    if (D_00512C88[idx].f800 != sec) {
        if (!_sceMcFatFlushFatCache(idx)) { *err = 0x8101006F; return 0; }
        if (!func_002BACB8(idx, D_00512C88[idx].buf2, sec, 1)) { *err = 0x8101006F; return 0; }
        D_00512C88[idx].f800 = sec;
    }
    D_00512C88[idx].buf2[lo] = val;
    D_00512C88[idx].f894 = 1;
    *err = 0;
    return 1;
}

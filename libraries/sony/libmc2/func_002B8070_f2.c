// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > func_002B8070_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B8070.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */

#define D_004AC1C8 D_00229F78
#define D_00512C88 D_002772C8
#define _sceMcCoreBlockErase func_00188400
#define _sceMcFatUnFormat func_00183EA0
#define func_002BAA20 func_00186B30
#define func_002BC788 func_00188530

typedef struct { int buf[0x100]; int buf2[0x100]; int f800; int f804; char cwd[0x84]; int f88C; int f890; int f894; } MC2Cache;

extern MC2Cache D_00512C88[];

extern const char D_004AC1C8[];

extern int func_002BC788(int);

extern int func_002BAA20(int, int *);

extern int _sceMcCoreBlockErase(int, int);

/* Unformats a card: forgets its cached state and erases every block. */
// src: SYPHON src/lib/func_002B8070.c _sceMcFatUnFormat
int _sceMcFatUnFormat(int idx)  {
    int info[4];
    int i, n;
    if (!func_002BC788(idx)) return 0x81010013;
    if (!func_002BAA20(idx, info)) return 0x8101006F;
    D_00512C88[idx].f894 = 0;
    D_00512C88[idx].f800 = -1;
    D_00512C88[idx].f804 = -1;
    D_00512C88[idx].f890 = 0;
    D_00512C88[idx].f88C = 0;
    __builtin_memcpy(D_00512C88[idx].cwd, D_004AC1C8, 2);
    n = info[2] / info[1];
    for (i = 0; i < n; i++) {
        if (!_sceMcCoreBlockErase(idx, i)) return 0x8101006F;
    }
    return 0;
}

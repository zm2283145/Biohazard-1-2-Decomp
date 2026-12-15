// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > unidentified > func_002B6A00_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B6A00.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define D_0048BD90 D_00216018
#define D_00512C88 D_002772C8
#define func_002B6A00 func_001828C0
#define func_002BACB8 func_00186DC8
typedef struct { int buf[0x200]; int f800; int f804; char cwd[0x8C]; int f894; } MC2Cache;
typedef struct { char pad[0x50]; int ifc[0x4D]; } MC2Super;
extern MC2Cache D_00512C88[];
extern MC2Super D_0048BD90[];
extern int func_002BACB8(int, void *, int, int);

/* Finds the FAT cluster that holds an entry: reads the card's indirect FAT through a one-cluster cache. */
// src: SYPHON src/lib/func_002B6A00.c func_002B6A00
int func_002B6A00(int idx, int n, int *err) {
    MC2Super *sb = &D_0048BD90[idx];
    int hi = n / 0x10000;
    int lo = n / 0x100 - hi * 0x100;
    int v;
    if (D_00512C88[idx].f804 != hi) {
        if (!func_002BACB8(idx, D_00512C88[idx].buf, sb->ifc[hi], 1)) {
            *err = 0x8101006F;
            return 0;
        }
        D_00512C88[idx].f804 = hi;
    }
    v = D_00512C88[idx].buf[lo];
    if (v < 0) {
        *err = 0x81019001;
        return 0;
    }
    *err = 0;
    return v;
}

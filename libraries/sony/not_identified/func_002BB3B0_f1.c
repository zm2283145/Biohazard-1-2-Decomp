// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002BB3B0_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_00186F70.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
typedef struct { int a; int b; int c; } G;
extern int D_0026D5C0[];
extern int _sceMcCoreReadPage2(int, int *, int, int, int);

/* Lists up to 32 blocks whose pages hold something other than all ones; returns 0 when a read fails. */
// src: SYPHON src/lib/func_00186F70.c func_00186F70
int func_00186F70(int idx, G *g, int *out) {
    int *buf = D_0026D5C0;
    int cnt = 0;
    int k;
    int n = g->c / g->b;
    for (k = 1; k < n; k++) {
        int j;
        int found;
        int base;
        if (cnt >= 32) return 1;
        found = 0;
        base = k * g->b;
        for (j = 0; j < g->b; j += 2) {
            unsigned int m;
            if (!_sceMcCoreReadPage2(idx, buf, base + j, 2, 0)) return 0;
            for (m = 0; m < g->a / 2; m++) {
                if (buf[m] != -1) {
                    found++;
                    break;
                }
            }
        }
        if (found > 0) {
            *out++ = k;
            cnt++;
        }
    }
    return 1;
}

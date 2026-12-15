// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > func_002B6258_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B6258.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define func_002B5948 sceMc2ChmodAsync
#define sceMc2Chmod func_001820E8
#define sceMc2Sync2 func_00181D30
extern void sceMc2Sync2(int a, int b, int* result);
extern int func_002B5948(int a, int b, unsigned short c, int d);

/* Runs sceMc2ChmodAsync and waits for its result. */
// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod
int sceMc2Chmod(int a, int b, int c, int d) {
    int r = func_002B5948(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

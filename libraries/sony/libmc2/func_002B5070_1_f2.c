// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > func_002B5070_1_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B5070.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define ChangeThreadPriority iChangeThreadPriority
#define D_00506B60 D_0026B1A0
#define sceMc2ChangeThreadPriority func_00180CC0
extern int D_00506B60;
extern void ChangeThreadPriority(int h, int n);

/* Changes the priority of the library's worker thread from an interrupt handler. */
// src: SYPHON src/lib/func_002B5070.c sceMc2ChangeThreadPriority
int sceMc2ChangeThreadPriority(int n) {
    if (n <= 0)
        return 0x81010016;
    ChangeThreadPriority(D_00506B60, n);
    return 0;
}

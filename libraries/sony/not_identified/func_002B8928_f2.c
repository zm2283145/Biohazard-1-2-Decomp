// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > not identified > func_002B8928_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B8928.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define D_00513DC0 D_00278400
#define _SetEntryByPos func_00184770
#define _sceMcFatGetNextClust func_00182B88
#define func_002BB2D0 func_00187390
#define func_002BB2E8 func_001873B0
typedef struct { char d[0x200]; } MC2Ent;
extern MC2Ent D_00513DC0[];
extern int func_002BB2D0(int, void *, int, int);
extern int func_002BB2E8(int, void *, int, int);
extern unsigned int _sceMcFatGetNextClust(int, unsigned int, int *);

/* Writes directory entry n of the directory that starts at cluster cl. */
// src: SYPHON src/lib/func_002B8928.c _SetEntryByPos
int _SetEntryByPos(int idx, MC2Ent *ent, unsigned int cl, int n) {
    int err = 0;
    for (;;) {
        if (n < 2) {
            if (!func_002BB2D0(idx, D_00513DC0, cl, 1)) {
                return 0x8101006F;
            }
            D_00513DC0[n] = *ent;
            return func_002BB2E8(idx, D_00513DC0, cl, 1) ? 0 : 0x8101006F;
        }
        cl = _sceMcFatGetNextClust(idx, cl, &err);
        if (err) {
            return err;
        }
        if (cl == 0xFFFFFFFF) {
            return 0x8101006F;
        }
        cl &= 0x7FFFFFFF;
        n -= 2;
    }
}

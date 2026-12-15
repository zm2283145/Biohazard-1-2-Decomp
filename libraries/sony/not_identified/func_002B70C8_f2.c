// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > not identified > func_002B70C8_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B70C8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define D_00513DC0 D_00278400
#define _GetEntryByPos func_00182F70
#define _sceMcFatGetNextClust func_00182BD0
#define func_002BB2D0 func_00187390
typedef struct { char d[0x200]; } MC2Ent;
extern MC2Ent D_00513DC0[];
extern int func_002BB2D0(int, void *, int, int);
extern unsigned int _sceMcFatGetNextClust(int, unsigned int, int *);

/* Reads directory entry n of the directory that starts at cluster cl; a cluster holds two entries. */
// src: SYPHON src/lib/func_002B70C8.c _GetEntryByPos
int _GetEntryByPos(int idx, MC2Ent *out, unsigned int cl, int n) {
    int err = 0;
    for (;;) {
        if (n < 2) {
            if (!func_002BB2D0(idx, D_00513DC0, cl, 1)) {
                return 0x8101006F;
            }
            *out = D_00513DC0[n];
            out->d[0x5F] = 0;
            return 0;
        }
        cl = _sceMcFatGetNextClust(idx, cl, &err);
        if (err == 0x81010059) {
            return 0x81010002;
        }
        if (err) {
            return err;
        }
        n -= 2;
    }
}

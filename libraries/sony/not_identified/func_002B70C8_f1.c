// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B70C8_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B70C8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_002BB2D0 delegate_libmc2_single_cluster_read_through_bulk_cache
typedef struct { char d[0x200]; } MC2Ent;
extern MC2Ent D_00269180[];
extern int func_002BB2D0(int, void *, int, int);
extern int _sceMcFatGetNextClust(int idx, int n, int *err);

/* Reads directory entry n of the directory that starts at cluster cl; a cluster holds two entries. */
// src: SYPHON src/lib/func_002B70C8.c _GetEntryByPos
int _GetEntryByPos(int idx, MC2Ent *out, int cl, int n) {
    int err = 0;
    for (;;) {
        if (n < 2) {
            if (!func_002BB2D0(idx, D_00269180, cl, 1)) return 0x8101006F;
            *out = D_00269180[n];
            out->d[0x5F] = 0;
            return 0;
        }
        cl = _sceMcFatGetNextClust(idx, cl, &err);
        if (err) return err;
        if (cl == -1) return 0x81010002;
        cl &= 0x7FFFFFFF;
        n -= 2;
    }
}

// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002BA6C8_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_00186288.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
extern int func_00183D48(int, int, char *);
extern int _sceMcFatSearchFile(int, char *, unsigned short *, int *, int *);
extern int _SetEntryByPos(int, unsigned short *, int, int);
extern int flush_and_invalidate_libmc2_bulk_cluster_cache_even_on_write_failure(int);

/* Changes the mode bits of a directory, keeping those the library owns. */
// src: SYPHON src/lib/func_00186288.c func_00186288
int func_00186288(int idx, int path, unsigned short mode) {
    char name[0x80];
    unsigned short st[0x100];
    int x, y;
    int r;
    r = func_00183D48(idx, path, name);
    if (r) return r;
    r = _sceMcFatSearchFile(idx, name, st, &x, &y);
    if (r != 0x81010011) return r;
    if (!(st[0] & 0x20)) return 0x81010014;
    st[0] = (st[0] & 0xE7F0) | (mode & 0x180F);
    r = _SetEntryByPos(idx, st, x, y);
    if (r) return r;
    return flush_and_invalidate_libmc2_bulk_cluster_cache_even_on_write_failure(idx) ? 0 : 0x8101006F;
}

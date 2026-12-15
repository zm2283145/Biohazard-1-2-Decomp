// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002BAD48_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/flush_and_invalidate_libmc2_bulk_cluster_cache_even_on_write_failure.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
typedef struct { int a; int b; int pad; int c; int d[0x800]; } R;
extern R D_00269580[];
extern int scale_libmc2_cluster_write_start_and_count_to_underlying_page_units(int, int *, int, int);

/* Writes the card's cached clusters and empties the cache, also when the write fails. */
// src: SYPHON src/lib/flush_and_invalidate_libmc2_bulk_cluster_cache_even_on_write_failure.c flush_and_invalidate_libmc2_bulk_cluster_cache_even_on_write_failure
int flush_and_invalidate_libmc2_bulk_cluster_cache_even_on_write_failure(int i) {
    int r;
    if (D_00269580[i].a == -1) return 1;
    r = scale_libmc2_cluster_write_start_and_count_to_underlying_page_units(i, D_00269580[i].d, D_00269580[i].a, D_00269580[i].c);
    D_00269580[i].a = -1;
    D_00269580[i].c = 0;
    return r;
}

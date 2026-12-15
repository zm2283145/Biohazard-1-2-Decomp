// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B6A00_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/lookup_libmc2_first_level_allocation_table_word_with_page_cache.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
typedef struct { int buf[0x200]; int f800; int f804; char cwd[0x8C]; int f894; } MC2Cache;
typedef struct { char pad[0x50]; int ifc[0x4D]; } MC2Super;
extern MC2Cache D_00268048[];
extern MC2Super D_00211F98[];
extern int scale_libmc2_cluster_read_start_and_count_to_underlying_page_units(int, void *, int, int);

/* Finds the FAT cluster that holds an entry: reads the card's indirect FAT through a one-cluster cache. */
// src: SYPHON src/lib/lookup_libmc2_first_level_allocation_table_word_with_page_cache.c lookup_libmc2_first_level_allocation_table_word_with_page_cache
int lookup_libmc2_first_level_allocation_table_word_with_page_cache(int idx, int n, int *err) {
    MC2Super *sb = &D_00211F98[idx];
    int hi = n / 0x10000;
    int lo = n / 0x100 - hi * 0x100;
    int v;
    if (D_00268048[idx].f804 != hi) {
        if (!scale_libmc2_cluster_read_start_and_count_to_underlying_page_units(idx, D_00268048[idx].buf, sb->ifc[hi], 1)) {
            *err = 0x8101006F;
            return 0;
        }
        D_00268048[idx].f804 = hi;
    }
    v = D_00268048[idx].buf[lo];
    if (v < 0) {
        *err = 0x81019001;
        return 0;
    }
    *err = 0;
    return v;
}

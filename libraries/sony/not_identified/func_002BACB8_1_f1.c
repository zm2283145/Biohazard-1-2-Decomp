// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002BACB8_1_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/scale_libmc2_cluster_read_start_and_count_to_underlying_page_units.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define scale_libmc2_cluster_read_start_and_count_to_underlying_page_units scale_libmc2_cluster_write_start_and_count_to_underlying_page_units
#define func_00187E68 _sceMcCoreWritePage

extern char D_00211FC2[];

extern int func_00187E68(int a, int b, int c, int d);

/* Writes clusters: turns them into pages with the superblock's pages per cluster. */
// src: SYPHON src/lib/scale_libmc2_cluster_read_start_and_count_to_underlying_page_units.c scale_libmc2_cluster_read_start_and_count_to_underlying_page_units
int scale_libmc2_cluster_read_start_and_count_to_underlying_page_units(int a, int b, int c, int d)  {
    int s = *(unsigned short*)(D_00211FC2 + a * 0x184); return func_00187E68(a, b, c * s, s * d);
}

// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > unidentified > func_002BB188_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BB188.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_002BB188 read_libmc2_cluster_from_bulk_cache_or_scaled_backend
typedef struct { int a; int b; int s; int c; char d[0x2000]; } R;
typedef struct { char pad0[0x2A]; unsigned short m; unsigned short n; char pad2E[6]; int base; char pad38[0x14C]; } Info;
extern R D_00269580[];
extern Info D_00211F98[];
extern void *memcpy(void *, const void *, unsigned int);
extern int scale_libmc2_cluster_read_start_and_count_to_underlying_page_units(int, char *, int, int);

/* Reads one cluster, from the write cache when it is there. */
// src: SYPHON src/lib/func_002BB188.c func_002BB188
int func_002BB188(int i, char *dst, int blk) {
    int sec = blk + D_00211F98[i].base;
    if (sec >= D_00269580[i].a && sec < D_00269580[i].a + D_00269580[i].c) {
        memcpy(dst, D_00269580[i].d + (sec - D_00269580[i].a) * 0x400, 0x400);
        return 1;
    }
    return scale_libmc2_cluster_read_start_and_count_to_underlying_page_units(i, dst, sec, 1);
}

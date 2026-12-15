// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002BADC0_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BADC0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
typedef struct { int a; int b; int s; int c; char d[0x2000]; } R;
typedef struct { char pad0[0x2A]; unsigned short m; unsigned short n; char pad2E[6]; int base; char pad38[0x14C]; } Info;
extern R D_00269580[];
extern Info D_00211F98[];
extern void *memcpy(void *, const void *, unsigned int);
extern int flush_and_invalidate_libmc2_bulk_cluster_cache_even_on_write_failure(int);

/* Writes one cluster through the cache, which collects up to eight neighbouring clusters of one block. */
// src: SYPHON src/lib/func_002BADC0.c _sceMcpWriteUserClustOnCache
int _sceMcpWriteUserClustOnCache(int i, char *src, int blk) {
    Info *p = &D_00211F98[i];
    int sec = blk + p->base;
    int s = sec * p->m / p->n;
    int r;
    if (D_00269580[i].a == -1) {
        D_00269580[i].a = sec;
        D_00269580[i].b = sec;
        D_00269580[i].s = s;
        D_00269580[i].c = 0;
        memcpy(D_00269580[i].d, src, 0x400);
        D_00269580[i].c++;
        return 1;
    }
    if (sec == D_00269580[i].b + 1 && D_00269580[i].c < 8 && D_00269580[i].s == s) {
        D_00269580[i].b = sec;
        memcpy(D_00269580[i].d + D_00269580[i].c * 0x400, src, 0x400);
        D_00269580[i].c++;
        return 1;
    }
    r = flush_and_invalidate_libmc2_bulk_cluster_cache_even_on_write_failure(i);
    D_00269580[i].a = sec;
    D_00269580[i].b = sec;
    D_00269580[i].s = s;
    D_00269580[i].c = 0;
    memcpy(D_00269580[i].d, src, 0x400);
    D_00269580[i].c++;
    return r;
}

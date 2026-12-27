// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 1 ONLY | libraries > sony > not identified > func_002B9F10_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_00185AD0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
void Libc_Strcpy__as_strcpy(char *, char *) __asm__("strcpy");
char * Libc_Strcat__as_strcat(char *, const char *) __asm__("strcat");
typedef struct { unsigned char zero,sec,min,hour,day,month; unsigned short year; } MCDate;
typedef struct { unsigned short mode,pad; int size; MCDate created; int cl,index; MCDate modified; int f20; char pad24[0x3c]; unsigned char extra; char rest[0x19f]; } MCEnt;
typedef struct { int busy; char pad[0x894]; } MCPortTail;
extern MCPortTail D_002688D8[];
extern int func_00183D48(int,char*,char*);
extern int _sceMcFatSearchFile(int,char*,MCEnt*,int*,int*);
extern int _sceMcFatGetDir(int,char*,int,int,int,int*);
extern int _SetEntryByPos(int,MCEnt*,int,int);
extern int _sceMcFatWriteFatData(int,int,int,int*);
extern int _sceMcFatGetNextClust(int,int,int*);
extern int _sceMcFatFlushFatCache(int);
extern int flush_and_invalidate_libmc2_bulk_cluster_cache_even_on_write_failure(int);

const char D_002234A0[] = "/*";

/* Deletes a file or an empty directory: marks its entry unused and frees its clusters. */
// src: SYPHON src/lib/func_00185AD0.c func_00185AD0
int func_00185AD0(int dev, char *path) {
    MCEnt st;
    char full[0x80];
    char tmp[0x80];
    int parent, index;
    int cnt;
    int err;
    int cur, cl;
    err = func_00183D48(dev, path, full);
    if (err) return err;
    err = _sceMcFatSearchFile(dev, full, &st, &parent, &index);
    if (err != 0x81010011) return err;
    if (!(st.mode & 2)) return 0x8101000D;
    if (st.mode & 0x20) {
        Libc_Strcpy__as_strcpy(tmp, full);
        Libc_Strcat__as_strcat(tmp, D_002234A0);
        err = _sceMcFatGetDir(dev, tmp, 0, -1, 0, &cnt);
        if (err) return err;
        if (cnt > 0) return 0x8101005A;
    }
    st.mode ^= 0x8000;
    err = _SetEntryByPos(dev, &st, parent, index);
    if (err) return err;
    if (!flush_and_invalidate_libmc2_bulk_cluster_cache_even_on_write_failure(dev)) goto fail;
    { int first = st.cl;
    if (first == -1) return 0;
    cl = first; }
    while (1) {
        cur = cl;
        cl = _sceMcFatGetNextClust(dev, cur, &err);
        if (err) return err;
        if (cl == -3) break;
        if (!(cl & 0x80000000)) break;
        _sceMcFatWriteFatData(dev, cur, cl ^ 0x80000000, &err);
        if (err) return err;
        if (cl == -1) break;
        cl &= 0x7FFFFFFF;
    }
    if (!_sceMcFatFlushFatCache(dev)) goto fail;
    if (!flush_and_invalidate_libmc2_bulk_cluster_cache_even_on_write_failure(dev)) {
fail:
        return 0x8101006F;
    }
    D_002688D8[dev].busy = 0;
    return 0;
}

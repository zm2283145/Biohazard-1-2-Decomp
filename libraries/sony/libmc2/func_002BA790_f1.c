// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002BA790_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BA790.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
char * Libc_Strcpy__as_strcpy(char *, const char *) __asm__("strcpy");
typedef struct { int x; char pad[0x894]; } E2BA790;
extern E2BA790 D_002688D4[];
extern int test_libmc2_handle_dbc_dma_socket_ready_class(int);
extern int _make_path(int, char *, char *);
extern int isCorrFname(char *);
extern int isCorrNameSize(char *);
extern char *strchr(const char *, int);
extern char *strrchr(const char *, int);
extern int _sceMcFatSearchFile(int, char *, unsigned short *, int *, int *);
extern int _SetEntryByPos(int, unsigned short *, int, int);
extern int flush_and_invalidate_libmc2_bulk_cluster_cache_even_on_write_failure(int);

/* Renames a file or directory; the new name must not exist yet. */
// src: SYPHON src/lib/func_002BA790.c _sceMcFatRename
int _sceMcFatRename(int idx, char *path, char *newname) {
    unsigned short st[0x100];
    char name[0x80];
    char buf[0x80];
    int x, y;
    int r;
    if (!test_libmc2_handle_dbc_dma_socket_ready_class(idx)) return 0x81010013;
    if (D_002688D4[idx].x == 0) return 0x8101006F;
    if (!_make_path(idx, path, name)) return 0x81010016;
    if (strchr(newname, '/')) return 0x81010016;
    Libc_Strcpy__as_strcpy(buf, name);
    Libc_Strcpy__as_strcpy(strrchr(buf, '/') + 1, newname);
    if (!isCorrFname(path)) return 0x81010016;
    if (!isCorrFname(newname)) return 0x81010016;
    if (!isCorrNameSize(path)) return 0x8101005B;
    if (!isCorrNameSize(newname)) return 0x8101005B;
    r = _sceMcFatSearchFile(idx, buf, st, &x, &y);
    if (r != 0x81010002) return r;
    r = _sceMcFatSearchFile(idx, name, st, &x, &y);
    if (r != 0x81010011) return r;
    Libc_Strcpy__as_strcpy((char *)st + 0x40, newname);
    r = _SetEntryByPos(idx, st, x, y);
    if (r) return r;
    return flush_and_invalidate_libmc2_bulk_cluster_cache_even_on_write_failure(idx) ? 0 : 0x8101006F;
}

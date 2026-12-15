// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B8260_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B8260.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_002BB2D0 delegate_libmc2_single_cluster_read_through_bulk_cache
typedef struct { unsigned short mode; char pad[0x3E]; char name[0x20]; char rest[0x1A0]; } MC2Dirent;
extern char D_00223430[];
extern char D_00223438[];
extern int strcmp(const char *, const char *);
extern unsigned int strlen(const char *);
extern int func_002BB2D0(int, void *, int, int);
extern int _sceMcFatGetNextClust(int, int, int *);

/* Looks for a name among the n entries of a directory that starts at cluster cl; *out gets the entry, *pos its
   place. */
// src: SYPHON src/lib/func_002B8260.c _SearchEntry
int _SearchEntry(int idx, MC2Dirent *out, int *pos, char *name, int cl, int n) {
    MC2Dirent buf[2];
    int err = 0;
    int first = 1;
    int k = 0;
    MC2Dirent *e;
    int i;
    /* match: the do/while(0) keeps the compiler from moving the return blocks out of the loop. */
    do {
    for (;;) {
        if (!func_002BB2D0(idx, buf, cl, 1)) return 0x8101006F;
        e = buf;
        if (first) {
            first = 0;
            if (strlen(e->name) >= 0x20) break;
            if (strcmp(e->name, D_00223430)) return 0x81019002;
            e++;
            if (strlen(e->name) >= 0x20) return 0x81019002;
            if (strcmp(e->name, D_00223438)) return 0x81019002;
            e = buf;
        }
        for (i = 0; i < 2 && n; i++, e++, k++) {
            if (e->mode & 0x8000) {
                e->name[0x1F] = 0;
                if (strcmp(name, e->name) == 0) {
                    if (out) *out = *e;
                    if (pos) *pos = k;
                    return 0;
                }
            }
            if (n > 0) n--;
        }
        cl = _sceMcFatGetNextClust(idx, cl, &err);
        if (err) return err;
        if (cl == -1) goto nf;
        cl &= 0x7FFFFFFF;
    }
    return 0x81019002;
nf:
    return 0x81010002;
    } while (0);
}

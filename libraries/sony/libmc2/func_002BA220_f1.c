// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002BA220_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BA220.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_002BB2D0 delegate_libmc2_single_cluster_read_through_bulk_cache
typedef struct { unsigned char zero, sec, min, hour, day, month; unsigned short year; } MCDate;
typedef struct {
    unsigned short mode, pad; int size; MCDate created; int cl; int index; MCDate modified;
    int f20; char pad24[0x1C]; char name[0x20]; char rest[0x1A0];
} MCEnt;
char * Libc_Strcpy__as_strcpy(char *, const char *) __asm__("strcpy");
typedef struct { unsigned short mode; unsigned short pad; int f4; int f8; int fC; int f10; char pad2[0x1EC]; } MCDirInfo;
typedef struct { MCDate created; MCDate modified; int size; unsigned short mode; short pad; char name[0x20]; } MCDirOut;
typedef struct { int x; char pad[0x894]; } E2BA220;
extern E2BA220 D_002688D4[];
extern MCEnt D_00269180[];
extern char D_00223430[];
extern char D_00223438[];
extern char D_00223448[];
extern int test_libmc2_handle_dbc_dma_socket_ready_class(int);
extern int _make_path(int, char *, char *);
extern int strcmp(const char *, const char *);
extern unsigned int strlen(const char *);
extern char *strrchr(const char *, int);
extern int _sceMcFatSearchFile(int, char *, MCDirInfo *, int *, int *);
extern int _GetEntryByPos(int, MCEnt *, int, int);
extern int func_002BB2D0(int, void *, int, int);
extern int isWildFit(char *, char *);
extern int _sceMcFatGetNextClust(int, int, int *);

/* Lists the entries of a directory whose names fit the pattern at the end of path, from entry start on. With max 0 or
   less they are only counted; *count gets the number. */
// src: SYPHON src/lib/func_002BA220.c _sceMcFatGetDir
int _sceMcFatGetDir(int dev, char *path, int start, int max, MCDirOut *out, int *count) {
    char buf[0x80];
    char dir[0x80];
    char pat[0x40];
    MCEnt ent;
    MCDirInfo st;
    int err;
    int done = 0;
    int n, i, cl;

    if (!test_libmc2_handle_dbc_dma_socket_ready_class(dev)) return 0x81010013;
    if (D_002688D4[dev].x == 0) return 0x8101006F;
    if (!_make_path(dev, path, buf) || !strcmp(buf, D_00223448)) return 0x81010016;
    Libc_Strcpy__as_strcpy(dir, buf);
    *strrchr(dir, '/') = 0;
    Libc_Strcpy__as_strcpy(pat, dir + strlen(dir) + 1);
    if (strlen(dir) == 0) {
        err = _sceMcFatSearchFile(dev, D_00223448, &st, 0, 0);
        if (err != 0x81010011) return err;
    } else {
        err = _sceMcFatSearchFile(dev, dir, &st, 0, 0);
        if (err != 0x81010011) return err;
    }
    if (!(st.mode & 0x20)) return 0x81010014;
    err = _GetEntryByPos(dev, &ent, st.f10, 0);
    if (err) {
        if (err == 0x81010002) err = 0x81019002;
        return err;
    }
    if (!(ent.mode & 0x8000)) return 0x81019002;
    if (strcmp(ent.name, D_00223430)) return 0x81019002;
    err = _GetEntryByPos(dev, &ent, st.f10, 1);
    if (err) {
        if (err == 0x81010002) err = 0x81019002;
        return err;
    }
    if (!(ent.mode & 0x8000)) return 0x81019002;
    if (strcmp(ent.name, D_00223438)) return 0x81019002;
    n = 0;
    if (start + 2 >= st.f4) {
        if (count) *count = 0;
        return 0;
    }
    cl = st.f10;
    start += 2;
    do {
        if (start < 2) {
            if (!func_002BB2D0(dev, D_00269180, cl, 1)) return 0x8101006F;
            for (i = start; i < 2; i++) {
                ent = D_00269180[i];
                ent.name[0x1F] = 0;
                if (!(ent.mode & 0x8000)) continue;
                if (ent.mode & 0x2000) continue;
                if (!isWildFit(ent.name, pat)) continue;
                if (out && max > 0) {
                    out->created = ent.created;
                    out->modified = ent.modified;
                    out->size = ent.size;
                    out->mode = ent.mode;
                    Libc_Strcpy__as_strcpy(out->name, ent.name);
                    out++;
                }
                n++;
                if (max > 0 && n >= max) {
                    done = 1;
                    break;
                }
            }
            start = 0;
        }
        if (done == 1) break;
        cl = _sceMcFatGetNextClust(dev, cl, &err);
        if (err) return err;
        if (cl == -1) break;
        if (start) start -= 2;
        cl &= 0x7FFFFFFF;
    } while (!done);
    if (count) *count = n;
    return 0;
}

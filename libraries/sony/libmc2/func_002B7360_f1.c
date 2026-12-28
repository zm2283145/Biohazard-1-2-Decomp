// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002B7360_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B7360.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_002BAA20 func_001865E0
#define func_002BAA38 delegate_libmc2_card_geometry_probe
int Libc_Strncmp__as_strncmp(const char *, const char *, int) __asm__("strncmp");
typedef struct { int buf[0x100]; int buf2[0x100]; int f800; int f804; char cwd[0x80]; int f888; int f88C; int f890; int f894; } MC2Cache;
typedef struct { char magic[0x1C]; char ver[0x14]; int f30; int f34; int f38; int f3C; char pad[0x130]; int f170; char pad2[0x10]; } MC2Super;
typedef struct { unsigned short mode; char pad[0x3E]; char name[0x20]; char rest[0x1A0]; } MC2Dirent;
typedef struct { int type; int f4; int free; } MC2Info;
extern MC2Cache D_00268048[];
extern MC2Super D_00211F98[];
extern char D_00223430[];
extern char D_00223438[];
extern char D_00223450[];
extern const char D_00223448[];
extern int strcmp(const char *, const char *);
extern int test_libmc2_handle_dbc_dma_socket_ready_class(int);
extern int func_002BAA38(int);
extern int func_002BAA20(int, int *);
extern int _sceMcpReadSysInfo(int);
extern void _reset_problem_patch(int, MC2Super *);
extern void _sceMcCoreWriteBack(int);
extern int func_00186F18(int, int);
extern int _GetEntryByPos(int, MC2Dirent *, int, int);
extern int _sceMcFatGetFreeClustSize(int, int *);

/* Checks a card and reads its superblock when it is new: *info gets its type, whether it is formatted and its free
   size. */
// src: SYPHON src/lib/func_002B7360.c _sceMcFatGetInfo
int _sceMcFatGetInfo(int idx, MC2Info *info) {
    int tmp[2];
    MC2Dirent ent;
    int err;
    MC2Super *sb = &D_00211F98[idx];
    int t;
    int cl, cnt, i, lim, n;

    if (!test_libmc2_handle_dbc_dma_socket_ready_class(idx)) return 0x81010013;
    if (info) {
        info->f4 = 0;
        info->type = 0;
        info->free = 0;
    }
    t = func_002BAA38(idx);
    if (t == 0) return 0x8101006F;
    if (t == 2) D_00268048[idx].f888 = 1;
    if (D_00268048[idx].f888) {
        if (!func_002BAA20(idx, tmp)) return 0x8101006F;
        if (tmp[0] == 0) return 0x8101006F;
        D_00268048[idx].f894 = 0;
        D_00268048[idx].f800 = -1;
        D_00268048[idx].f804 = -1;
        D_00268048[idx].f890 = 0;
        __builtin_memcpy(D_00268048[idx].cwd, D_00223448, 2);
        if (!_sceMcpReadSysInfo(idx)) return 0x8101006F;
        if (info) info->type = 2;
        if (Libc_Strncmp__as_strncmp(sb->magic, D_00223450, 0x1B)) {
            if (info) info->f4 = 0;
            return 0x8101002F;
        }
        n = (sb->ver[0] - '0') * 10 + (sb->ver[2] - '0');
        if (n < 11) return 0x81010086;
        _reset_problem_patch(idx, sb);
        _sceMcCoreWriteBack(idx);
        cl = sb->f34;
        lim = sb->f30 / 1000 * 1000 + 1;
        cnt = 0;
        for (i = 0; i < sb->f38; i++) {
            if (cnt == lim) sb->f170 = cl - sb->f34;
            if (func_00186F18(idx, cl++) == 0) cnt++;
        }
        err = _GetEntryByPos(idx, &ent, sb->f3C, 0);
        if (err) return err;
        if (!(ent.mode & 0x8000)) return 0x8101002F;
        if (strcmp(ent.name, D_00223430)) return 0x8101002F;
        err = _GetEntryByPos(idx, &ent, sb->f3C, 1);
        if (err) return err;
        if (!(ent.mode & 0x8000)) return 0x8101002F;
        if (strcmp(ent.name, D_00223438)) return 0x8101002F;
        D_00268048[idx].f88C = 1;
    }
    if (!D_00268048[idx].f88C) return 0x8101002F;
    if (info) {
        n = _sceMcFatGetFreeClustSize(idx, &err);
        if (err) return err;
        info->f4 = D_00268048[idx].f88C;
        info->free = n;
        info->type = 2;
    }
    if (D_00268048[idx].f888) {
        D_00268048[idx].f888 = 0;
        return 0x81019003;
    }
    return 0;
}

unsigned int __tbl_D_00211F98_f1_0[52] __asm__("D_00211F98") __attribute__((section(".data.D_00211F98"))) = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

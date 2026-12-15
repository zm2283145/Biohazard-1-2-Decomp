// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B8188_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_00183D48.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_002BAA50 delegate_libmc2_card_device_status_query
typedef struct { int x; char pad[0x894]; } E2B8188;
extern E2B8188 D_002688D4[];
extern int test_libmc2_handle_dbc_dma_socket_ready_class(int);
extern int _make_path(int, char *, char *);
extern int isCorrFname(char *);
extern int isCorrNameSize(char *);
extern int func_002BAA50(int);

/* Turns a path into a full path in out and checks it; returns 0 or an error. */
// src: SYPHON src/lib/func_00183D48.c func_00183D48
int func_00183D48(int idx, char *path, char *out) {
    if (!test_libmc2_handle_dbc_dma_socket_ready_class(idx)) return 0x81010013;
    if (D_002688D4[idx].x == 0) return 0x8101006F;
    if (!_make_path(idx, path, out)) return 0x81010016;
    if (!isCorrFname(out)) return 0x81010016;
    if (!isCorrNameSize(out)) return 0x8101005B;
    return func_002BAA50(idx) ? 0 : 0x8101006F;
}

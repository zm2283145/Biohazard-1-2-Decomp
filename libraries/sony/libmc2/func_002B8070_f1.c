// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002B8070_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B8070.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define func_002BAA20 func_001865E0

typedef struct { int buf[0x100]; int buf2[0x100]; int f800; int f804; char cwd[0x84]; int f88C; int f890; int f894; } MC2Cache;

extern MC2Cache D_00268048[];

extern const char D_00223448[];

extern int test_libmc2_handle_dbc_dma_socket_ready_class(int);

extern int func_002BAA20(int, int *);

extern int _sceMcCoreBlockErase(int, int);

/* Unformats a card: forgets its cached state and erases every block. */
// src: SYPHON src/lib/func_002B8070.c _sceMcFatUnFormat
int _sceMcFatUnFormat(int idx)  {
    int info[4];
    int i, n;
    if (!test_libmc2_handle_dbc_dma_socket_ready_class(idx)) return 0x81010013;
    if (!func_002BAA20(idx, info)) return 0x8101006F;
    D_00268048[idx].f894 = 0;
    D_00268048[idx].f800 = -1;
    D_00268048[idx].f804 = -1;
    D_00268048[idx].f890 = 0;
    D_00268048[idx].f88C = 0;
    __builtin_memcpy(D_00268048[idx].cwd, D_00223448, 2);
    n = info[2] / info[1];
    for (i = 0; i < n; i++) {
        if (!_sceMcCoreBlockErase(idx, i)) return 0x8101006F;
    }
    return 0;
}

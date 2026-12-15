// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libnetcnfif > copy in netwk > sce_sync.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_0027D438.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_0048B378 g_sema_callrpc
extern volatile int D_0048B378;
extern int WaitSema(int);
extern int PollSema(int);
extern int sce_delete_sema(void);


// src: SYPHON src/lib/func_0027D438.c sce_sync
int sce_sync(int mode) {
    int r = 1;
    if (D_0048B378 < 0) return -1;
    switch (mode) {
    case 0:
        WaitSema(D_0048B378);
        r = 0;
        sce_delete_sema();
        break;
    case 1:
        if (PollSema(D_0048B378) == -1) break;
        r = 0;
        sce_delete_sema();
        break;
    default:
        return -0x65;
    }
    return r;
}

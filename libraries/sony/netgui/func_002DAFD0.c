// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > netgui > func_002DAFD0.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002DAFD0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_003B3200 g_sema_callrpc
#define func_00105370 DeleteSema
#define func_002DAFD0 sce_delete_sema
extern int D_003B3200;
int DIntr(void);
void EIntr(void);
void func_00105370(int);


// src: PES6 src/sdk/netcnfif/func_002DAFD0.c func_002DAFD0
int func_002DAFD0(void) {
    int intr = DIntr();
    int sema = D_003B3200;

    D_003B3200 = -1;
    if (intr) {
        EIntr();
    }
    if (sema >= 0) {
        func_00105370(sema);
    }
    return 0;
}

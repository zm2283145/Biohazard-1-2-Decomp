// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > libmc2 > func_002B51E0.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B51E0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_002BC7E8 signal_shared_libmc2_work_dispatch_semaphore_candidate
typedef struct { int a; volatile int op; int x8; volatile int xC; } R2B51E0;
extern int D_00211F90;
extern R2B51E0 D_0025BA00;
extern int test_libmc2_handle_zero_or_one_has_registered_device_record_candidate(void);
extern void func_002BC7E8(void);

// src: SYPHON src/lib/func_002B51E0.c sceMc2GetInfoAsync
int sceMc2GetInfoAsync(int a, int c) {
    if (D_00211F90 == 0) return 0x81018001;
    if (!test_libmc2_handle_zero_or_one_has_registered_device_record_candidate()) return 0x81018002;
    if (D_0025BA00.op) return 0x81010010;
    D_0025BA00.xC = c;
    D_0025BA00.op = 2;
    D_0025BA00.a = a;
    func_002BC7E8();
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002B4D08_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B4D08.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_004E9B70 _gp
#include "sdk/libdbc/ee_kernel_types.h"

typedef struct { int status; void* func; void* stack; int stack_size; void* gp_reg; int initial_priority; int current_priority; unsigned int attr; unsigned int option; int pad[15]; } TP2B4D08;
typedef struct { int x0; int x4; int x8; } T2B4D08;
extern int D_00211F90[];
extern int D_0025BA04;
extern T2B4D08 D_0025BF20;
extern char D_0025BF40[];
extern char D_004E9B70[];
extern void basic_thread(void);
extern int sceMc2End(void);
extern void _sceMcCoreInit(void);
extern void _sceMcpInit(void);
extern void _sceMcFatInit(void);
extern int CreateThread(TP2B4D08* p);
extern int StartThread(int th, void* arg);

/* Starts the memory card library: two semaphores, the worker thread and the three inner layers. mode must be 0. */
// src: SYPHON src/lib/func_002B4D08.c sceMc2Init
int sceMc2Init(int mode) {
    TP2B4D08 tp;
    SemaParam sp;

    if (D_00211F90[0] == 1) return 0;
    if (mode != 0) return 0x81010016;
    D_00211F90[0] = 1;
    D_0025BF20.x0 = -1;
    D_0025BF20.x4 = -1;
    D_0025BF20.x8 = -1;
    sp.initCount = 0;
    sp.maxCount = 1;
    D_0025BF20.x4 = CreateSema(&sp);
    if (D_0025BF20.x4 < 0) return 0x81018003;
    sp.initCount = 0;
    sp.maxCount = 1;
    D_0025BF20.x8 = CreateSema(&sp);
    if (D_0025BF20.x8 < 0) {
        sceMc2End();
        return 0x81018003;
    }
    D_0025BA04 = 0;
    tp.func = basic_thread;
    tp.stack = D_0025BF40;
    tp.stack_size = 0xC000;
    tp.gp_reg = D_004E9B70;
    tp.initial_priority = 1;
    D_0025BF20.x0 = CreateThread(&tp);
    if (D_0025BF20.x0 < 0) {
        sceMc2End();
        return 0x81018004;
    }
    _sceMcCoreInit();
    _sceMcpInit();
    _sceMcFatInit();
    StartThread(D_0025BF20.x0, 0);
    return 0;
}

int D_00211F90[2] = {
    0, 0,
};

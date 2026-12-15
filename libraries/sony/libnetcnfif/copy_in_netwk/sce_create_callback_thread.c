// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libnetcnfif > copy in netwk > sce_create_callback_thread.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_0027D1D0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_004E9B70 _gp
#define D_00506140 gcallback
typedef struct { int status; void* func; void* stack; int stack_size; void* gp_reg; int initial_priority; int current_priority; unsigned int attr; unsigned int option; } TP27D1D0;
typedef struct { unsigned char b[16]; } B27D1D0;
extern char D_004E9B70[];
extern B27D1D0 D_00506140;
extern void sce_callback_function(void* p);
extern int CreateThread(TP27D1D0* p);
extern int StartThread(int th, void* arg);
extern int DeleteThread(int th);

// src: SYPHON src/lib/func_0027D1D0.c sce_create_callback_thread
int sce_create_callback_thread(B27D1D0* arg, void* stack, int size, int prio) {
    TP27D1D0 tp;
    int th;
    tp.func = sce_callback_function;
    tp.stack = stack;
    tp.stack_size = size;
    tp.initial_priority = prio;
    tp.gp_reg = D_004E9B70;
    th = CreateThread(&tp);
    if (th <= 0) return -1;
    D_00506140 = *arg;
    if (StartThread(th, 0) < 0) {
        DeleteThread(th);
        return -1;
    }
    return th;
}

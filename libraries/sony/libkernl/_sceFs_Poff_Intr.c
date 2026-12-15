// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > _sceFs_Poff_Intr.c */
/* From Sly 2's decomp (Komasia/sly2-decomp, used with the author's permission): src/lib/_sceFs_Poff_Intr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define D_0044BE40 sceCbPoff_Gp

typedef struct { void (*func)(void *); void *arg; } PoffCb;
extern void *D_0044BE40;
// src: SLY2 src/lib/_sceFs_Poff_Intr.c _sceFs_Poff_Intr
void _sceFs_Poff_Intr(void *pkt, PoffCb *cb) {
    void (*f)(void *) = cb->func;
    if (f) {
        void *gp;
        __asm__ volatile("move %0, $gp\n\tlw $gp, %1" : "=&r"(gp) : "m"(D_0044BE40));
        f(cb->arg);
        __asm__ volatile("move $gp, %0" : : "r"(gp));
    }
    __asm__ volatile("sync");
    __asm__ volatile("ei");
}

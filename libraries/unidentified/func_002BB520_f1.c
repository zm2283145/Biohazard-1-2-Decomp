// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 1 ONLY | libraries > unidentified > func_002BB520_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BB520.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_002BC808 wait_libmc2_shared_work_dispatch_semaphore_second_entry
typedef struct { int gen; int x4; int x8; char pad[0x74]; } E2BB520;
extern E2BB520 D_0026FE80[];
extern int D_002122A0[];
extern void func_002BC808(void);
extern void SyncDCache(void *, void *);
extern int sceDbcGetConnection(int);

/* Waits for the card's answer and returns the newer of the two receive buffers; without one its result is set to 0. */
// src: SYPHON src/lib/func_002BB520.c SyncDma
E2BB520 *SyncDma(int a) {    E2BB520 *p = D_0026FE80;
    E2BB520 *q;
    int g0;
    D_002122A0[0] = 0;
    func_002BC808();
    SyncDCache(p, (char *)p + 0xFF);
    g0 = p->gen;
    q = p + 1;
    if (g0 > D_002122A0[0] && g0 > q->gen) {
        D_002122A0[0] = g0;
        return p;
    }
    if (q->gen > D_002122A0[0] && q->gen > g0) {
        D_002122A0[0] = q->gen;
        return &D_0026FE80[1];
    }    if (sceDbcGetConnection(a) == 3) {
        p->x8 = 0;
        return p;
    }
    p->x8 = 0;
    return p;
}

int D_002122A0[6] = {
    0, 0, 0x49497350, 0x6462696C, 0x20206362, 0x30303832,
};

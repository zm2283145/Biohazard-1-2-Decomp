// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libmpeg > func_0010B488.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/libmpeg/func_0010B488.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
typedef struct { int (*func)(void *, int *, void *); void *arg; void *gp; } CbB488;
typedef struct { int f0; int f4; int f8; CbB488 cb[1]; } CbTblB488;
typedef struct { char pad[0x40]; CbTblB488 *tbl; } ObjB488;
static __inline__ void *ChangeGP_B488(void *gp) {
    void *old;
    /* $gp swap: register moves only expressible in asm */
    __asm__ volatile("move %0, $gp\n\tmove $gp, %1" : "=&r"(old) : "r"(gp) : "memory");
    return old;
}
static __inline__ void SetGP_B488(void *gp) {
    /* $gp restore: register move only expressible in asm */
    __asm__ volatile("move $gp, %0" : : "r"(gp) : "memory");
}
// src: SYPHON src/lib/libmpeg/func_0010B488.c _dispatchMpegCallback
int _dispatchMpegCallback(ObjB488 *o, int *id) __asm__("_sceMpegDispatchMpegCallback");
int _dispatchMpegCallback(ObjB488 *o, int *id) {
    int r = 0;
    if (o != 0) {
        CbTblB488 *t = o->tbl;
        if (t != 0) {
            int (*f)(void *, int *, void *) = t->cb[*id].func;
            if (f != 0) {
                void *save = ChangeGP_B488(t->cb[*id].gp);
                r = f(o, id, t->cb[*id].arg);
                SetGP_B488(save);
            }
        }
    }
    return r;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > func_002B5EA8_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B5EA8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define D_00506640 D_0026AC80
#define D_00506B68 D_0026B1A8
#define sceMc2Sync2 func_00181D30
typedef struct { int a; int op; int x8; } RQ;
extern RQ D_00506640;
extern int D_00506B68;
extern int WaitSema(int);
extern int PollSema(int);

/* Waits for the pending command (poll 0) or looks whether it has ended. Returns 1 when it has, 0 when not and -1
   when nothing is pending; *op gets the command, *res its result. */
// src: SYPHON src/lib/func_002B5EA8.c sceMc2Sync2
int sceMc2Sync2(int poll, int *op, int *res) {
    RQ *r = &D_00506640;
    if (r->op == 0) return -1;
    if (op) *op = r->op;
    if (poll == 0) {
        WaitSema(D_00506B68);
        if (res) *res = r->x8;
    } else {
        if (PollSema(D_00506B68) < 0) return 0;
        if (res) *res = r->x8;
    }
    if (op) *op = r->op;
    r->op = 0;
    return 1;
}

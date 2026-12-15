// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libnetcnfif > copy in netwk > create_mc2_socket.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BC868.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
typedef struct { int state; int x4; int x8; int pad[5]; int x20; int x24; } CtxC868;
extern CtxC868 D_006B9640;
extern char D_006B9680[];
extern int sceMc2SearchSocket(int, int);
extern int sceMc2CreateSocket(CtxC868 *, void *);

// src: SYPHON src/lib/func_002BC868.c create_mc2_socket
int create_mc2_socket(int a) {
    int r, k;
    r = sceMc2SearchSocket(a, 0);
    if (r >= 0) {
        D_006B9640.x20 = r;
    } else if (D_006B9640.x4 == -1) {
        D_006B9640.state = 2;
        D_006B9640.x4 = a;
        D_006B9640.x8 = 0;
        k = sceMc2CreateSocket(&D_006B9640, D_006B9680); if (k < 0) return -1; D_006B9640.x20 = k;
    }
    D_006B9640.x24++;
    return 0;
}

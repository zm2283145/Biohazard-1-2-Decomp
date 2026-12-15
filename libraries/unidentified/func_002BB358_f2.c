// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > unidentified > func_002BB358_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BB358.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define D_0048BD90 D_00216018
#define func_002BB300 func_001873D0
#define func_002BB358 func_00187418
typedef struct {
    int pad[10];
    unsigned short pad2;
    unsigned short num;
    unsigned short den;
    unsigned short pad3;
    int rest[(0x184 - 0x30) / 4];
} Rec2BB358;

extern Rec2BB358 D_0048BD90[];
extern int func_002BB300(int, int);

/* Returns whether a cluster lies in a bad block. */
// src: SYPHON src/lib/func_002BB358.c func_002BB358
int func_002BB358(int i, int x) {
    Rec2BB358* r = &D_0048BD90[i];
    return func_002BB300(i, x * r->num / r->den);
}

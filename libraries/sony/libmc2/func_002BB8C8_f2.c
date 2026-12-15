// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > func_002BB8C8_f2.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/func_002BB8C8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define D_00518A08 D_0027D048
#define _sceMcCoreDeleteSocket func_001886F0
#define func_002BB898 func_001886C0
typedef struct { int used; int sock; int pad[7]; } Sock;  /* Outbreak's socket entry is 0x24 bytes (the donor's 0x1C) */
extern Sock D_00518A08[];
extern int func_002BB898(int);
extern int sceDbcDeleteSocket(int);

/* Closes a socket and frees its entry; returns 0 when the entry is not in use. */
// src: SYPHON src/lib/func_002BB8C8.c _sceMcCoreDeleteSocket (with Outbreak's socket entry size)
int _sceMcCoreDeleteSocket(int i) {
    if (func_002BB898(i) == 0) return 0;
    sceDbcDeleteSocket(D_00518A08[i].sock);
    D_00518A08[i].used = 0;
    return 1;
}

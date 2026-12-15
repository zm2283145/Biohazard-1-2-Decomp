// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libkernl > libkernl_114668_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libkernl/libkernl_114668.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define D_00486258 _bind
#define D_004E6000 cd
#define D_004E6040 rdata
#define D_004E6080 sdata

extern int D_00486258;

extern char D_004E6000[];

extern int D_004E6040[];

extern int D_004E6080[];

extern int sceSifCallRpc(void *cd, int fno, int mode, void *send, int ssize, void *recv, int rsize, void *endf, void *endp);

/* Asks the IOP's memory service for the size of the block at an address (RPC 9); 0 when it is not bound, 0xFFFFFFFF
   when the call fails. */
// src: SYPHON src/lib/libkernl/libkernl_114668.c sceSifQueryBlockSize
unsigned int sceSifQueryBlockSize(int a0)  {
    if (D_00486258 < 0) return 0;
    D_004E6080[0] = a0;
    if (sceSifCallRpc(D_004E6000, 9, 0, D_004E6080, 4, D_004E6040, 4, 0, 0) < 0) return 0xFFFFFFFF;
    return D_004E6040[0];
}

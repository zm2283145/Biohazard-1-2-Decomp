// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > libkernl_115448.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libkernl/libkernl_115448.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

typedef struct { unsigned long psize:8; unsigned long dsize:24; int dest; unsigned int cmd; int opt; int length,mode; char args[80]; } ResetPacket5618;

typedef struct { void *src; unsigned int dest; int size,attr; } Dma5618;

extern ResetPacket5618 D_00240B40;

extern int sceSifExecNotifyHandler(int,int);

extern void sceSifStopDma(void);

extern unsigned int sceSifGetReg(unsigned int);

extern void sceSifWriteBackDCache(void *,int);

extern int sceSifSetReg(unsigned int,unsigned int);

extern int sceSifSetDma(Dma5618 *,int);

// src: SYPHON src/lib/libkernl/libkernl_115448.c sceSifResetIop
int sceSifResetIop(char *args,int mode)  {
 Dma5618 dma;
 int n;
 unsigned int dest;
 sceSifExecNotifyHandler(0,0);sceSifExecNotifyHandler(1,0);
 sceSifStopDma();dest=sceSifGetReg(0x80000000);
 D_00240B40.mode=mode;
 for(n=0;args[n];n++)D_00240B40.args[n]=args[n];
 D_00240B40.dest=0;
 D_00240B40.length=n;
 D_00240B40.cmd=0x80000003;
 D_00240B40.dsize=0;
 D_00240B40.psize=0x68;
 dma.src=&D_00240B40;dma.dest=dest;dma.size=0x68;dma.attr=0x44;
 sceSifWriteBackDCache(&D_00240B40,0x68);
 sceSifSetReg(4,0x40000);
 if(sceSifSetDma(&dma,1)){
  sceSifSetReg(4,0x10000);sceSifSetReg(4,0x20000);
  sceSifSetReg(0x80000002,0);sceSifSetReg(0x80000000,0);
  return 1;
 }
 return 0;
}

#if 0 /* merge_units */

extern unsigned int sceSifGetReg(int);

#endif /* merge_units */
#define sceSifGetReg(a0) (sceSifGetReg((unsigned int)(a0))) /* merge_units */
#undef sceSifGetReg /* merge_units */

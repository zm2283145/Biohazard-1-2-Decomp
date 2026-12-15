// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > 00349e30_1.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/00349e30.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define SFD_SetOutVol CFT_MakeArgb8888ColAdjTbl
#define func_0036CA38 sfxcnv_MakeColAdjTbl

extern void SFD_SetOutVol(int a0, int a1);

// src: GODHAND src/cod/00349e30.c func_0036CA38
void func_0036CA38(int *a0, int a1)  { SFD_SetOutVol(*(int *)((char *)a0 + 0x3C), a1); }

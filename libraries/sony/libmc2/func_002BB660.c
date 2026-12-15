// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libmc2 > func_002BB660.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/func_002BB660.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define D_00518A04 D_0026DDC4
extern void iSignalSema(int a);
extern int D_00518A04;
// src: SYPHON src/lib/func_002BB660.c sceMc2SifCallback
void sceMc2SifCallback(void) {
    iSignalSema(D_00518A04);
    __asm__ __volatile__("sync");
    __asm__ __volatile__("ei");
}

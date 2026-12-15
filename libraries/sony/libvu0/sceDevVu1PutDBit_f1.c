// cc: ee-gcc2.9-991111 -O2
/* FILE 1 ONLY | libraries > sony > libvu0 > sceDevVu1PutDBit_f1.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/libvu0/sceDevVu1PutDBit.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

typedef unsigned int u_int;

#define CFC2(value, reg) __asm__ volatile ("cfc2 %0, " reg : "=r" (value))
#define CTC2(value, reg) __asm__ volatile ("ctc2 %0, " reg : : "r" (value))
#define VU_FBRST "$vi28"

/* Sets whether VU1 stops on the D bit (FBRST bit 10). */
// src: PES6 src/sdk/libvu0/sceDevVu1PutDBit.c sceDevVu1PutDBit
void sceDevVu1PutDBit(int bit)  {
    u_int fbrst;

    CFC2(fbrst, VU_FBRST);
    if (bit == 1) {
        fbrst |= 0x400;
    } else {
        fbrst &= ~0x400;
    }
    CTC2(fbrst, VU_FBRST);
}

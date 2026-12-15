// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libvu0 > sceDevVu1PutTBit_f2.c */
/* Sony's device library (libdev): whether VU1 stops on the T bit.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission):
   src/sdk/libvu0/sceDevVu1PutTBit.c. */
#define sceDevVu1PutTBit func_00102468
#define CFC2(value, reg) __asm__ volatile ("cfc2 %0, " reg : "=r" (value))
#define CTC2(value, reg) __asm__ volatile ("ctc2 %0, " reg : : "r" (value))
#define VU_FBRST "$vi28"

typedef unsigned int u_int;

/* Sets whether VU1 stops on the T bit (FBRST bit 11). */
// src: PES6 src/sdk/libvu0/sceDevVu1PutTBit.c sceDevVu1PutTBit
void sceDevVu1PutTBit(int bit) {
    u_int fbrst;

    CFC2(fbrst, VU_FBRST);
    if (bit == 1) {
        fbrst |= 0x800;
    } else {
        fbrst &= ~0x800;
    }
    CTC2(fbrst, VU_FBRST);
}

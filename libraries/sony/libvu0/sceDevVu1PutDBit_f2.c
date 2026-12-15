// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libvu0 > sceDevVu1PutDBit_f2.c */
/* Sony's device library (libdev): whether VU1 stops on the D bit.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission):
   src/sdk/libvu0/sceDevVu1PutDBit.c. */
#define sceDevVu1PutDBit func_00102438
#define CFC2(value, reg) __asm__ volatile ("cfc2 %0, " reg : "=r" (value))
#define CTC2(value, reg) __asm__ volatile ("ctc2 %0, " reg : : "r" (value))
#define VU_FBRST "$vi28"

typedef unsigned int u_int;

/* Sets whether VU1 stops on the D bit (FBRST bit 10). */
// src: PES6 src/sdk/libvu0/sceDevVu1PutDBit.c sceDevVu1PutDBit
void sceDevVu1PutDBit(int bit) {
    u_int fbrst;

    CFC2(fbrst, VU_FBRST);
    if (bit == 1) {
        fbrst |= 0x400;
    } else {
        fbrst &= ~0x400;
    }
    CTC2(fbrst, VU_FBRST);
}

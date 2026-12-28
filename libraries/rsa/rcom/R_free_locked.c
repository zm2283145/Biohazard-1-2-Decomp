// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > rcom > R_free_locked.c */
/* NETHTTP.BIN: RCOM's R_free_locked: frees locked memory through the installed hook.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxahx.c. */

extern void (*D_00718688)(void *);

// src: DW4 src/cri/adxahx.c ADXB_ExecOneAhx
void R_free_locked(void *p) {
    D_00718688(p);
}

#ifdef VERSION_F2
extern unsigned char free[];
extern unsigned char malloc[];
unsigned int __tbl_D_00718688_f2_0[2] __asm__("D_00718688") __attribute__((section(".data.D_00718688"))) = {
    (unsigned int)&free, (unsigned int)&malloc,
};
#else
extern unsigned char free[];
extern unsigned char malloc[];
unsigned int __tbl_D_00718688_f1_0[2] __asm__("D_00718688") __attribute__((section(".data.D_00718688"))) = {
    (unsigned int)&free, (unsigned int)&malloc,
};
#endif

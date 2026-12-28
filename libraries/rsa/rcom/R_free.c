// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > rcom > R_free.c */
/* NETHTTP.BIN: RCOM's R_free: frees a block through the installed hook.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxahx.c. */

extern void (*D_00718694)(void *);

// src: DW4 src/cri/adxahx.c ADXB_ExecOneAhx
void R_free(void *p) {
    D_00718694(p);
}

#ifdef VERSION_F2
extern unsigned char realloc[];
extern unsigned char free[];
unsigned int __tbl_D_00718690_f2_0[2] __asm__("D_00718690") __attribute__((section(".data.D_00718690"))) = {
    (unsigned int)realloc, (unsigned int)free,
};
#else
extern unsigned char realloc[];
extern unsigned char free[];
unsigned int __tbl_D_00718690_f1_0[2] __asm__("D_00718690") __attribute__((section(".data.D_00718690"))) = {
    (unsigned int)realloc, (unsigned int)free,
};
#endif

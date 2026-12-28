// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXM_IsSetupThrd.c */
/* CRI ADX on the PS2: whether the threads are there.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#define adxm_setup_count adxm_init_level
#include "cri/adx_ps2.h"

extern int adxm_setup_count;

#ifdef VERSION_F2
char f2_D_00222D08[48] = "\nADXPS2 Ver.2.45 Build:Jul 28 2003 17:50:00\n";

/* The first variable of CRI's adxps2.c. The file also holds the thread stacks, which need 16 bytes, so its data
   starts on 16. */
unsigned int adxps2_build[2] __attribute__((aligned(16))) = {
    (unsigned int)f2_D_00222D08, 0x00000000U,
};
#else
char D_0021C108[48] = "\nADXPS2 Ver.2.45 Build:Jul 28 2003 17:50:00\n";

/* The first variable of CRI's adxps2.c. The file also holds the thread stacks, which need 16 bytes, so its data
   starts on 16. */
unsigned int adxps2_build[2] __attribute__((aligned(16))) = {
    (unsigned int)D_0021C108, 0x00000000U,
};
#endif

/* Whether the CRI threads have been set up. */
// src: DW4 src/cri/adxps2.c ADXM_IsSetupThrd
int ADXM_IsSetupThrd(void) {
    return adxm_setup_count != 0;
}

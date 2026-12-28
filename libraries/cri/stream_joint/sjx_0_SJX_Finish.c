// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > stream joint > sjx_0_SJX_Finish.c */
/* CRI joint exchange between the EE and the IOP (SJX): closing it.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sjx.c. */
#include "cri/dtx.h"
#include "sdk/sifdev.h"

extern int sjx_init_cnt;
extern int sjx_iopheap;
extern DtxObj *sjx_dtx;

/* Closes the exchange after the last use and frees its memory on the IOP. */
// src: DW4 src/cri/sjx.c SJX_Finish
void SJX_Finish(void) {
    if (--sjx_init_cnt == 0) {
        DTX_Destroy(sjx_dtx);
        sjx_dtx = 0;
        if (sjx_iopheap != 0) {
            sceSifFreeIopHeap(sjx_iopheap);
            sjx_iopheap = 0;
        }
        DTX_Finish();
    }
}

#ifdef VERSION_F2
unsigned int __tbl_sjx_dtx_f2_0[2] __asm__("sjx_dtx") __attribute__((section(".data.sjx_dtx"))) = {
    0x00000000U, 0x00000000U,
};
#else
unsigned int __tbl_sjx_dtx_f1_0[2] __asm__("sjx_dtx") __attribute__((section(".data.sjx_dtx"))) = {
    0x00000000U, 0x00000000U,
};
#endif

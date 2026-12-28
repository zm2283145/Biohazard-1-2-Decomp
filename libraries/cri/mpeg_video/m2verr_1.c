// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > mpeg video > m2verr_1.c */
/* CRI MPV movie decoder: clearing its error function and error record. DW4's M2V decoder has the same code.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/m2verr.c. */
#include "cri/m2v.h"

void MPVERR_InitErrInf(M2vErrInf *inf);
extern M2vErrInf mpverrinf;

// src: DW4 src/cri/m2verr.c M2VERR_Init

/* Clears the library's own error record. */
void MPVERR_Init(void) {
    MPVERR_InitErrInf(&mpverrinf);
}

/* Takes the error function out of an error record and clears its code. */
// src: DW4 src/cri/m2verr.c M2VERR_InitErrInf
void MPVERR_InitErrInf(M2vErrInf *inf) {
    inf->func = 0;
    inf->obj = 0;
    inf->code = 0;
    inf->reserved[0] = 0;
    inf->reserved[1] = 0;
}

#ifdef VERSION_F2
unsigned int __tbl_mpverrinf_f2_0[10] __asm__("mpverrinf") __attribute__((section(".data.mpverrinf"))) = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};
#else
unsigned int __tbl_mpverrinf_f1_0[10] __asm__("mpverrinf") __attribute__((section(".data.mpverrinf"))) = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};
#endif

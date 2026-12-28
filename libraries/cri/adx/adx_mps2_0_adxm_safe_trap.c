// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adx_mps2_0_adxm_safe_trap.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_mps2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/common_11.h"
#include "cri/svm_2.h"
#include "cri/cri_adxt_2.h"
#include "cri/adx_ps2_2.h"
#include "cri/cri_xpt_2.h"
#include "cri/eekernel_7.h"
#include "cri/eeregs_4.h"
#if defined(TARGET_PS2)

extern Sint64 adxm_safe_cnt;

#else

extern Sint64 adxm_safe_cnt;

#endif
#if defined(TARGET_PS2)
#else
#endif

// src: SF3 src/anniversary/cri/libadxe/adx_mps2.c adxm_safe_trap
void adxm_safe_trap()  {
    adxm_safe_cnt += 1;
}

#if defined(TARGET_PS2)
#else
#endif

#ifdef VERSION_F2
unsigned int __tbl_adxm_safe_cnt_f2_0[2] __asm__("adxm_safe_cnt") __attribute__((section(".data.adxm_safe_cnt"))) = {
    0x00000000U, 0x00000000U,
};
#else
unsigned int __tbl_adxm_safe_cnt_f1_0[2] __asm__("adxm_safe_cnt") __attribute__((section(".data.adxm_safe_cnt"))) = {
    0x00000000U, 0x00000000U,
};
#endif

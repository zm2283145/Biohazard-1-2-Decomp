// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adx_mps2_0_adxm_goto_mwidle_border.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_mps2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define adxm_id_mwidle adxm_id_usridle
#define adxm_save_tprm D_001F29E4
#include "cri/common_11.h"
#include "cri/svm_2.h"
#include "cri/cri_adxt_2.h"
#include "cri/adx_ps2_2.h"
#include "cri/cri_xpt_2.h"
#include "cri/eekernel_7.h"
#include "cri/eeregs_4.h"
#if defined(TARGET_PS2)

extern Sint32 adxm_save_tprm[12];

extern Sint32 volatile adxm_id_mwidle;

extern Sint32 volatile adxm_id_usridle;

#else

extern Sint32 adxm_save_tprm[12];

extern Sint32 volatile adxm_id_mwidle;

extern Sint32 volatile adxm_id_usridle;

#endif
#if defined(TARGET_PS2)
#else
#endif

void adxm_goto_svr_border(Sint32 tid, Sint32 priority);

// src: SF3 src/anniversary/cri/libadxe/adx_mps2.c adxm_goto_mwidle_border
void adxm_goto_mwidle_border() __asm__("adxm_goto_usridle_border");

void adxm_goto_mwidle_border()  {
    adxm_goto_svr_border(adxm_id_mwidle, adxm_save_tprm[6]);
}

#if defined(TARGET_PS2)
#else
#endif

#ifndef VERSION_F2
unsigned int __tbl_D_001F29F8_f1_0[2] __asm__("D_001F29F8") __attribute__((section(".data.D_001F29F8"))) = {
    0x00000000U, 0x00000000U,
};
#endif

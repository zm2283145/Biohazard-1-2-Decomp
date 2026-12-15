// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > adx_mps2_0_adxm_safe_proc.c */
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

extern Sint64 volatile adxm_safe_loop;

extern Sint64 volatile adxm_safe_exit;

#else

extern Sint64 volatile adxm_safe_loop;

extern Sint64 volatile adxm_safe_exit;

#endif
#if defined(TARGET_PS2)
#else
#endif

void adxm_safe_trap();

// src: SF3 src/anniversary/cri/libadxe/adx_mps2.c adxm_safe_proc
void adxm_safe_proc()  {
    while (adxm_safe_loop == 0) {
        adxm_safe_trap();
    }

    adxm_safe_exit = 1;
    ExitDeleteThread();
}

#if defined(TARGET_PS2)
#else
#endif

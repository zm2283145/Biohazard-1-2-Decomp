// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adx_mps2_0_adxm_goto_svr_border.c */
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

extern Sint32 adxm_save_tprm[12];

extern Sint32 volatile adxm_goto_border_flag;

#else

extern Sint32 adxm_save_tprm[12];

extern Sint32 volatile adxm_goto_border_flag;

#endif
#if defined(TARGET_PS2)
#else
#endif

Sint32 adxm_ResumeThread(Sint32 tid);

Sint32 adxm_SuspendThread(Sint32 tid);

void adxm_WakeupThread(Sint32 tid);

char D_0021C138[112] = {
    49, 48, 54, 48, 49, 48, 50, 58, 32, 73, 110, 116, 101, 114, 110, 97, 108, 32, 69, 114, 114, 111, 114, 58, 32, 97,
    100, 120, 109, 95, 103, 111, 116, 111, 95, 115, 118, 114, 95, 98, 111, 114, 100, 101, 114, 0, 0, 0, 0, 0, 0, 0, 0,
    0, -128, 71, 0, 0, 0, 72, 0, 0, 64, 72, 0, 0, -128, 72, 0, 0, -96, 72, 0, 0, -64, 72, 0, 0, -32, 72, 0, 0, 0, -55,
    0, 0, -32, -56, 0, 0, -64, -56, 0, 0, -96, -56, 0, 0, -128, -56, 0, 0, 64, -56, 0, 0, 0, -56, 0, 0, -128, -57,
};

// src: SF3 src/anniversary/cri/libadxe/adx_mps2.c adxm_goto_svr_border
void adxm_goto_svr_border(Sint32 tid, Sint32 priority)  {
    Sint32 var_s0;

    if (tid != TH_SELF) {
        adxm_goto_border_flag = 1;

        ChangeThreadPriority(tid, adxm_save_tprm[0]);

        for (var_s0 = 0; var_s0 < 200000000; var_s0++) {
            adxm_WakeupThread(tid);
            adxm_ResumeThread(tid);

            if (adxm_goto_border_flag == 0) {
                break;
            }
        }

        if (var_s0 == 200000000) {
            SVM_CallErr1(D_0021C138 /* "1060102: Internal Error: adxm_goto_svr_border" */);
        }

        ChangeThreadPriority(tid, priority);
        adxm_SuspendThread(tid);

        // block the tail call
        while (0) {
            // Do nothing
        }
    }
}

#if defined(TARGET_PS2)
#else
#endif

void adxm_WakeupThread(Sint32 tid);

Sint32 adxm_ResumeThread(Sint32 tid);

Sint32 adxm_SuspendThread(Sint32 tid);

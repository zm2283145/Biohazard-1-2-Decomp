// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adx_mps2_0_ADXM_SetupThrd.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_mps2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */

#define adxm_waiting_main_th_flag adxm_vsync_waiting
#include "cri/common_11.h"
#include "cri/svm_2.h"
#include "cri/cri_adxt_2.h"
#include "cri/adx_ps2_2.h"
#include "cri/cri_xpt_2.h"
#include "cri/eekernel_7.h"
#include "cri/eeregs_4.h"
extern Char8* volatile adxps2_build;

extern Sint32 adxm_init_level;

extern Sint32 adxm_save_tprm[12];

extern Sint32 volatile adxm_waiting_main_th_flag;

extern Sint32 volatile adxm_id_main;

extern Sint32 adxm_main_prio_def;
void _adxm_lock();

void _adxm_unlock();

void adxm_goto_mwidle_border();

void adxm_SetupSafeThrd();

void adxm_SetupVsyncThrd();

void adxm_SetupFsThrd();

void adxm_SetupMwIdleThrd();

/* Sets up the CRI server threads with the given priorities (or the defaults) on the first call, and counts
   the calls. */
/* likely: ADXM_SetupThrd (high; SF3's ADXM_SetupThrd is this code; the list's ADXPS2_SetupThrd fits
   expand_legacy_four_word_CRI_worker_configuration_and_initialize, which calls this, better) */
// src: SF3 src/anniversary/cri/libadxe/adx_mps2.c ADXM_SetupThrd
void ADXM_SetupThrd(ADXM_TPRM* tprm) __asm__("ADXPS2_SetupThrd");

volatile Sint32 adxm_vsync_waiting = 0;

void ADXM_SetupThrd(ADXM_TPRM* tprm)  {
    struct ThreadParam param;
    ADXM_TPRM_EX* tprm_ex = (ADXM_TPRM_EX*)tprm;

    adxps2_build;

    adxm_waiting_main_th_flag = 0;

    if (adxm_init_level == 0) {
        SVM_Init();
        SVM_SetCbLock(_adxm_lock, NULL);
        SVM_SetCbUnlock(_adxm_unlock, NULL);

        if (tprm == NULL) {
            adxm_save_tprm[5] = 24;
            adxm_save_tprm[0] = 1;
            adxm_save_tprm[1] = 8;
            adxm_save_tprm[3] = 16;
            adxm_save_tprm[4] = 18;
            adxm_save_tprm[6] = 25;
        } else {
            adxm_save_tprm[5] = tprm_ex->prio_main;
            adxm_save_tprm[0] = tprm_ex->prio_lock;
            adxm_save_tprm[1] = tprm_ex->prio_safe;
            adxm_save_tprm[3] = tprm_ex->prio_usrvsync;
            adxm_save_tprm[4] = tprm_ex->prio_vsync;
            adxm_save_tprm[6] = tprm_ex->prio_mwidle;
        }

        adxm_id_main = GetThreadId();
        ReferThreadStatus(adxm_id_main, &param);
        adxm_main_prio_def = param.currentPriority;
        adxm_SetupSafeThrd();
        adxm_SetupVsyncThrd();
        adxm_SetupFsThrd();
        adxm_SetupMwIdleThrd();
        ChangeThreadPriority(adxm_id_main, adxm_save_tprm[5]);
        SVM_SetCbBdr(6, adxm_goto_mwidle_border, 0);
    }

    adxm_init_level += 1;
}

void ADXPS2_SetupThrd(ADXPS2_TPRM* tprm);

#ifdef VERSION_F2
unsigned int __tbl_adxm_save_tprm_f2_0[8] __asm__("adxm_save_tprm") __attribute__((section(".data.adxm_save_tprm"))) = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U,
};
#else
unsigned int __tbl_adxm_save_tprm_f1_0[2] __asm__("adxm_save_tprm") __attribute__((section(".data.adxm_save_tprm"))) = {
    0x00000000U, 0x00000000U,
};
#endif

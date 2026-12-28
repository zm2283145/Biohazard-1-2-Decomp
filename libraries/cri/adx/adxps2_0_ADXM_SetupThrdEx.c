// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXM_SetupThrdEx.c */
/* CRI ADX on the PS2: setting up the threads.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
/* likely: these names (high; DW4's code and its adxm_* names) */
#define ADXM_SetupThrdEx initialize_extended_six_worker_cri_configuration_on_first_reference_candidate
#define adxm_SetupUsrVsyncThrd create_start_and_prioritize_cri_worker_12abf8_candidate
#define adxm_SetupUsrIdleThrd create_start_prioritize_cri_worker_12af60_return_other_worker_id_candidate
#include "sdk/libkernl/eekernel.h"
#include "cri/adx_ps2.h"

extern char *volatile adxps2_build;
extern int adxm_init_level;
extern AdxmThreadPrmEx adxm_save_tprm;
extern volatile int adxm_id_main;
extern int adxm_main_prio_def;
extern int adxm_init_ex;

void _adxm_lock(void *obj);
void _adxm_unlock(void *obj);
void adxm_goto_mwidle_border(void *obj);
void adxm_goto_usridle_border(void *obj);
void adxm_SetupSafeThrd(void);
void adxm_SetupVsyncThrd(void);
void adxm_SetupFsThrd(void);
void adxm_SetupMwIdleThrd(void);
void adxm_SetupUsrVsyncThrd(void);
void adxm_SetupUsrIdleThrd(void);

/* Sets up the six CRI threads on the first call, with the priorities given or the defaults, and counts the calls.
   ADXM_SetupThrd makes only four: not the user vertical sync and user idle threads. (In DW4 the caller also gives the
   stacks of those two.) */
// src: DW4 src/cri/adxps2.c ADXM_SetupThrdEx
void ADXM_SetupThrdEx(AdxmThreadPrmEx *tprm) {
    struct ThreadParam param;

    adxps2_build; /* CRI's version text; reading it keeps it in the program */
    if (adxm_init_level == 0) {
        SVM_Init();
        SVM_SetCbLock(_adxm_lock, 0);
        SVM_SetCbUnlock(_adxm_unlock, 0);
        if (tprm == 0) {
            adxm_save_tprm.mainPrio = 24;
            adxm_save_tprm.lockPrio = 1;
            adxm_save_tprm.safePrio = 8;
            adxm_save_tprm.usrVsyncPrio = 15;
            adxm_save_tprm.vsyncPrio = 16;
            adxm_save_tprm.fsPrio = 18;
            adxm_save_tprm.mwIdlePrio = 25;
            adxm_save_tprm.usrIdlePrio = 26;
        } else {
            adxm_save_tprm.mainPrio = tprm->mainPrio;
            adxm_save_tprm.lockPrio = tprm->lockPrio;
            adxm_save_tprm.safePrio = tprm->safePrio;
            adxm_save_tprm.usrVsyncPrio = tprm->usrVsyncPrio;
            adxm_save_tprm.vsyncPrio = tprm->vsyncPrio;
            adxm_save_tprm.fsPrio = tprm->fsPrio;
            adxm_save_tprm.mwIdlePrio = tprm->mwIdlePrio;
            adxm_save_tprm.usrIdlePrio = tprm->usrIdlePrio;
        }
        adxm_id_main = GetThreadId();
        ReferThreadStatus(adxm_id_main, &param);
        adxm_main_prio_def = param.currentPriority;
        adxm_SetupSafeThrd();
        adxm_SetupUsrVsyncThrd();
        adxm_SetupVsyncThrd();
        adxm_SetupFsThrd();
        adxm_SetupMwIdleThrd();
        adxm_SetupUsrIdleThrd();
        ChangeThreadPriority(adxm_id_main, adxm_save_tprm.mainPrio);
        SVM_SetCbBdr(6, adxm_goto_mwidle_border, 0);
        SVM_SetCbBdr(7, adxm_goto_usridle_border, 0);
        adxm_init_ex = 1;
    }
    adxm_init_level++;
}

#ifdef VERSION_F2
unsigned int __tbl_adxm_init_ex_f2_0[2] __asm__("adxm_init_ex") __attribute__((section(".data.adxm_init_ex"))) = {
    0x00000000U, 0x00000000U,
};
#else
unsigned int __tbl_adxm_init_ex_f1_0[2] __asm__("adxm_init_ex") __attribute__((section(".data.adxm_init_ex"))) = {
    0x00000000U, 0x00000000U,
};
#endif

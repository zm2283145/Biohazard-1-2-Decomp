// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > adx_mps2_0_ADXM_ShutdownThrd.c */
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

extern Sint32 adxm_init_level;

extern Sint32 volatile adxm_id_main;

extern Sint32 adxm_main_prio_def;

#else

extern Sint32 adxm_init_level;

extern Sint32 volatile adxm_id_main;

extern Sint32 adxm_main_prio_def;

#endif
#if defined(TARGET_PS2)
#else
#endif

void adxm_ShutdownFsThrd();

void adxm_ShutdownMwIdleThrd();

void adxm_ShutdownPreProcedure();

void adxm_ShutdownSafeThrd();

void adxm_ShutdownVsyncThrd();

#if defined(TARGET_PS2)
#else
#endif

void adxm_ShutdownPreProcedure();

// src: SF3 src/anniversary/cri/libadxe/adx_mps2.c ADXM_ShutdownThrd
void ADXM_ShutdownThrd()  {
    if (--adxm_init_level == 0) {
        adxm_ShutdownPreProcedure();
        adxm_ShutdownMwIdleThrd();
        adxm_ShutdownFsThrd();
        adxm_ShutdownVsyncThrd();
        adxm_ShutdownSafeThrd();
        ChangeThreadPriority(adxm_id_main, adxm_main_prio_def);
        SVM_SetCbLock(NULL, NULL);
        SVM_SetCbUnlock(NULL, NULL);
        SVM_Finish();
    }
}

void adxm_ShutdownMwIdleThrd();

void adxm_ShutdownVsyncThrd();

void adxm_ShutdownFsThrd();

void adxm_ShutdownSafeThrd();

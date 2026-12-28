// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adx_inis_0_ADXT_Init.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_inis.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/common_11.h"
#include "cri/structs_2.h" // This import shouldn't be necessary, but right now it is
#include "cri/adx_crs.h"
#include "cri/adx_errs.h"
#include "cri/adx_rnap.h"
#include "cri/adx_sjd.h"
#include "cri/adx_stmc.h"
#include "cri/adx_tlk.h"
#include "cri/dtx_2.h"
#include "cri/lsc_2.h"
#include "cri/lsc_err.h"
#include "cri/lsc_ini.h"
#include "cri/svm_2.h"
#include "cri/cri_adxt_2.h"
#include "cri/cri_mw.h"
#include "cri/string_5.h"

extern Char8* volatile adxt_build[];


extern Sint32 adxt_svr_main_id[];

extern Sint32 adxt_vsync_svr_flag;


Sint32 volatile adxt_vsync_cnt = 0;

ADX_TALK adxt_obj[ADXT_MAX_OBJ] = {0};

Sint32 adxt_exec_tsvr(void* object);

Sint32 adxt_exec_fssvr(void* object);

void adxini_rnaerr_cbfn(void* object, Char8* msg);

void adxini_lscerr_cbfn(void* object, Char8* msg);

Sint32 adxt_exec_main_thrd(void* object);

Sint32 adxt_exec_main_nothrd(void* object);

Sint32 adxt_exec_tsvr(void* object);

Sint32 adxt_exec_fssvr(void* object);

Sint32 adxt_init_cnt = 0;

Sint32 adxt_svr_fs_id = 0;

#ifdef VERSION_F2
char D_00222B38[56] = "\nADXT/PS2EE Ver.8.92 Build:Jul 28 2003 17:49:58\n";
#else
char D_0021BF38[56] = "\nADXT/PS2EE Ver.8.92 Build:Jul 28 2003 17:49:58\n";
#endif

// src: SF3 src/anniversary/cri/libadxe/adx_inis.c ADXT_Init
void ADXT_Init()  {
    Bool is_thread_setup;
    adxt_build[0];

    if (adxt_init_cnt == 0) {
        ADXCRS_Init();
        ADXCRS_Lock();
        SJUNI_Init();
        SJRBF_Init();
        SJMEM_Init();
        ADXERR_Init();
        ADXSTM_Init();
        ADXSJD_Init();
        ADXF_Init();

#if defined(TARGET_PS2)
        ADXRNA_Init();
#endif

        LSC_Init();
        SVM_Init();
        ADXRNA_EntryErrFunc(adxini_rnaerr_cbfn, NULL);
        LSC_EntryErrFunc(adxini_lscerr_cbfn, NULL);
        memset(adxt_obj, 0, sizeof(adxt_obj));
        is_thread_setup = ADXM_IsSetupThrd();

        if ((is_thread_setup == 1) && (adxt_vsync_svr_flag == 1)) {
            SVM_SetCbSvrId(2, 1, adxt_exec_tsvr, NULL);
            adxt_svr_fs_id = SVM_SetCbSvr(4, adxt_exec_fssvr, NULL);
            adxt_svr_main_id[0] = SVM_SetCbSvr(5, adxt_exec_main_thrd, NULL);
        } else {
            adxt_svr_main_id[0] = SVM_SetCbSvr(5, adxt_exec_main_nothrd, NULL);
        }

        adxt_vsync_cnt = 0;
        ADXT_SetDefSvrFreq(60);
        ADXCRS_Unlock();
    }

    adxt_init_cnt += 1;
}

#ifdef VERSION_F2
Char8 * volatile adxt_build[6] = {
    (Char8 *volatile)D_00222B38, 0, (Char8 *volatile)0x4b52414d, (Char8 *volatile)0x7864613a,
    (Char8 *volatile)0x626f5f74, (Char8 *volatile)0x6a,
};
#else
Char8 * volatile adxt_build[6] = {
    (Char8 *volatile)D_0021BF38, 0, (Char8 *volatile)0x4b52414d, (Char8 *volatile)0x7864613a,
    (Char8 *volatile)0x626f5f74, (Char8 *volatile)0x6a,
};
#endif

Sint32 adxt_svr_main_id[2] = {
    0, 1,
};

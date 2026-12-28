// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adx_fsvr.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_fsvr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/common_11.h"
#include "cri/adx_crs.h"
#include "cri/adx_stmc.h"
#include "cri/cri_cvfs_2.h"
#include "cri/cri_srd_2.h"
#include "cri/cri_adxf_2.h"
#include "cri/cri_xpt_2.h"

extern Sint32 adxt_fssvr_enter_cnt[];

// src: SF3 src/anniversary/cri/libadxe/adx_fsvr.c ADXT_ExecFsSvr
void ADXT_ExecFsSvr()  {
    ADXCRS_Lock();

    if (adxt_fssvr_enter_cnt[0] != 0) {
        ADXCRS_Unlock();
        return;
    }

    adxt_fssvr_enter_cnt[0] = 1;
    ADXCRS_Unlock();
    ADXSTM_ExecServer();
    adxt_fssvr_enter_cnt[0] = 2;
    cvFsExecServer();
    adxt_fssvr_enter_cnt[0] = 3;
    SRD_ExecServer();
    adxt_fssvr_enter_cnt[0] = 4;
    cvFsExecServer();
    adxt_fssvr_enter_cnt[0] = 5;
    ADXSTM_ExecServer();
    adxt_fssvr_enter_cnt[0] = 6;
    ADXF_ExecServer();
    adxt_fssvr_enter_cnt[0] = 0;
}

Sint32 adxt_fssvr_enter_cnt[2] = {
    0, 0,
};

// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adx_tlk.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_tlk.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/common_11.h"
#include "cri/adx_amp.h"
#include "cri/adx_crs.h"
#include "cri/adx_dcd3.h"
#include "cri/adx_errs.h"
#include "cri/adx_inis.h"
#include "cri/adx_rnap.h"
#include "cri/adx_sjd.h"
#include "cri/adx_stmc.h"
#include "cri/lsc_2.h"
#include "cri/ps2_rna.h"
#include "cri/structs_2.h"
#include "cri/cri_adxt_2.h"
#include "cri/sj_3.h"
#include "cri/string_5.h"

extern Sint32 adxt_tsvr_enter_cnt;

void adxt_start_sj(ADXT adxt, SJ sj);

#ifndef VERSION_F2
char D_0021CB78[40] = "E02080812 ADXT_StartSj: parameter error";
#endif

// src: SF3 src/anniversary/cri/libadxe/adx_tlk.c adxt_start_stm
void adxt_start_stm(ADXT adxt, const Char8* fname, void* dir, s32 arg3, Sint32 file_sct)  {
    ADXSTM_SetBufSize(adxt->stm, adxt->minsct << 11, adxt->maxsct << 11);
    ADXSTM_SetEos(adxt->stm, 25);
    ADXSTM_EntryEosFunc(adxt->stm, NULL, NULL);
    ADXSTM_Seek(adxt->stm, 0);
    ADXSTM_StopNw(adxt->stm);
    ADXSTM_ReleaseFileNw(adxt->stm);
    ADXSTM_BindFileNw(adxt->stm, fname, dir, arg3, file_sct);
    ADXSTM_Start(adxt->stm);
    adxt_start_sj(adxt, adxt->sjf);
}

// src: SF3 src/anniversary/cri/libadxe/adx_tlk.c ADXT_GetTimeSfreq2
void ADXT_GetTimeSfreq2(ADXT adxt, Sint32* ncount, Sint32* tscale)  {
    Uint8 stat = adxt->stat;

    if ((Uint32)(stat - 3) < 2) {
        *tscale = ADXSJD_GetSfreq(adxt->sjd);
        *ncount = (ADXSJD_GetDecNumSmpl(adxt->sjd) - (ADXRNA_GetNumData(adxt->rna) + ADXT_GetNumSmplObuf(adxt, 0))) +
                  adxt->decofst;
    } else if (adxt->stat == ADXT_STAT_PLAYEND) {
        *ncount = ADXSJD_GetTotalNumSmpl(adxt->sjd);
        *tscale = ADXSJD_GetSfreq(adxt->sjd);
        *ncount *= (16 / ADXSJD_GetOutBps(adxt->sjd));
        *ncount += adxt->decofst;
    } else {
        *ncount = 0;
        *tscale = 1;
    }

    *ncount += adxt->time_ofst;
}

#if defined(TARGET_PS2)
#else
#endif

Sint32 ADXT_GetNumSmplObuf(ADXT adxt, Sint32 chno);

// src: SF3 src/anniversary/cri/libadxe/adx_tlk.c ADXT_ExecServer
void ADXT_ExecServer()  {
    Sint32 i;

    ADXCRS_Lock();

    if (adxt_tsvr_enter_cnt != 0) {
        ADXCRS_Unlock();
        return;
    }

    adxt_tsvr_enter_cnt = 1;
    ADXCRS_Unlock();

    ADXCRS_Lock();
    ADXSJD_ExecServer();
    adxt_tsvr_enter_cnt = 2;

    for (i = 0; i < ADXT_MAX_OBJ; i++) {
        if (adxt_obj[i].used == 1) {
            ADXT_ExecHndl(&adxt_obj[i]);
        }
    }

    adxt_tsvr_enter_cnt = 3;
    ADXRNA_ExecServer();
    adxt_tsvr_enter_cnt = 0;
    ADXCRS_Unlock();
}

extern char D_0021CB78[];

/* Plays from a stream joint. */
void ADXT_StartSj(ADXT adxt, SJ sj) {
    if (adxt == NULL || sj == NULL) {
        ADXERR_CallErrFunc1(D_0021CB78);
        return;
    }
    ADXT_Stop(adxt);
    ADXCRS_Lock();
    adxt_start_sj(adxt, sj);
    ((signed char *)adxt)[2] = 3;
    ((signed char *)adxt)[0x98] = 1;
    ADXCRS_Unlock();
}

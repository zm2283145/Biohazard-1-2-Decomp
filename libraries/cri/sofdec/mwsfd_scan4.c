// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfd_scan4.c */
/* CRI Sofdec player library: its server functions, ending it, and the last error.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfd.c. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/cri_adxt.h"
#include "cri/svm.h"

extern int mwsfd_init_cnt;
int mwPlySfdFinish(void);
void MWSFSVM_EntryIdVfunc(int id, SvmSvrFunc fn, void *obj);
void MWSFSVM_EntryMainFunc(SvmSvrFunc fn, void *obj);
void MWSFSVM_EntryIdleFunc(SvmSvrFunc fn, void *obj);

/* Registers the library's vertical sync, main and idle functions with the Sofdec server. */
// src: DW4 src/cri/mwsfd.c mwsflib_SetSvrFunc
void mwsflib_SetSvrFunc(MwsfdInitPrm *iprm) {
    MWSFSVM_EntryIdVfunc(2, mwsfsvr_VsyncSvr, 0);
    MWSFSVM_EntryMainFunc(mwsfsvr_MainSvr, 0);
    MWSFSVM_EntryIdleFunc(mwsfsvr_IdleSvr, 0);
}

/* Counts a user out; with the last one, ends every player in use and the libraries under it. */
// src: DW4 src/cri/mwsfd.c mwPlyFinishSfdFx
void mwPlyFinishSfdFx(void) {
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();
    MwsfdPly *ply;
    int i;

    if (--mwsfd_init_cnt != 0) {
        return;
    }
    ply = work->ply;
    for (i = 0; i < MWSFD_NPLY; i++) {
        if (ply->used == 1) {
            mwSfdDestroy(ply);
        }
        ply++;
    }
    MWSFSVM_DeleteVfunc();
    MWSFSVM_DeleteMainFunc();
    MWSFSVM_DeleteIdleFunc();
    MWSFSFX_Finish();
    LSC_Finish();
    mwPlySfdFinish();
    ADXT_Finish();
    MWSTM_FinishStatic();
    SJUNI_Finish();
    SJMEM_Finish();
    SJRBF_Finish();
    MWSFSVM_Finish();
}

/* Keeps the code of the last error and returns it. */
int MWSFLIB_SetErrCode(int code) {
    MWSFLIB_GetLibWorkPtr()->errCode = code;
    return code;
}

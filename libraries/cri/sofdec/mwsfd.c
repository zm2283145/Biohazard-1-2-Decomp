// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwsfd.c */
/* CRI Sofdec player library: its settings, default conditions and the error function of its file list.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfd.c. */
#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

extern int mwsfd_init_cnt[];
extern int mwsfd_err_mwsfdhn[];

/* The error function of the file list (LSC): reports the message. */
// src: DW4 src/cri/mwsfd.c mwsflib_LscErrFunc
void mwsflib_LscErrFunc(void *obj, const char *msg) {
    MWSFSVM_Error(msg);
}

/* Sets whether players get a buffer for the pictures' user data. */
// src: DW4 src/cri/mwsfd.c MWSFD_SetUsePicUsr
void MWSFD_SetUsePicUsr(int enable) {
    MWSFLIB_GetLibWorkPtr()->picUsrEnable = enable;
}

/* Whether players get a buffer for the pictures' user data. */
// src: DW4 src/cri/mwsfd.c MWSFD_GetUsePicUsr
int MWSFD_GetUsePicUsr(void) {
    return MWSFLIB_GetLibWorkPtr()->picUsrEnable;
}

/* Sets the library's "pause bdr" switch; DW4's header calls the member waitSvrOnStart. */
// src: DW4 src/cri/mwsfd.c MWSFD_SetPauseBdr
void MWSFD_SetPauseBdr(int wait) {
    MWSFLIB_GetLibWorkPtr()->waitSvrOnStart = wait;
}

/* The library's "pause bdr" switch. */
// src: DW4 src/cri/mwsfd.c MWSFD_GetPauseBdr
int MWSFD_GetPauseBdr(void) {
    return MWSFLIB_GetLibWorkPtr()->waitSvrOnStart;
}

/* Sets the library's default conditions: 27 to the vertical sync rate, 7 (skipping empty B pictures) to 1. */
// src: DW4 src/cri/mwsfd.c mwsflib_SetDefCond
void mwsflib_SetDefCond(MwsfdInitPrm *prm) {
    MWSFD_SetCond(0, 27, (int)prm->vhz);
    MWSFD_SetCond(0, 7, 1);
}

/* Starts the library again with new parameters, if it has been started. */
// src: DW4 src/cri/mwsfd.c mwPlyResetSfdFx
void mwPlyResetSfdFx(MwsfdInitPrm *iprm) {
    if (mwsfd_init_cnt[0] != 0) {
        mwsfd_init_cnt[0] = 0;
        mwPlyInitSfdFx(iprm);
    }
}

/* Ends the Sofdec library under the player. */
// src: DW4 src/cri/mwsfd.c mwPlySfdFinish
int mwPlySfdFinish(void) {
    SFD_Finish();
    return 0;
}

/* The player that the last error was reported for. */
// src: DW4 src/cri/mwsfd.c MWSFD_GetErrMwplyHn
int MWSFD_GetErrMwplyHn(void) {
    return mwsfd_err_mwsfdhn[0];
}

/* Sets the library's seek switch. */
// src: DW4 src/cri/mwsfd.c MWSFLIB_SetSeekFlg
void MWSFLIB_SetSeekFlg(int flag) {
    MWSFLIB_GetLibWorkPtr()->workFlag = flag;
}

/* The library's seek switch. */
// src: DW4 src/cri/mwsfd.c MWSFLIB_GetSeekFlg
int MWSFLIB_GetSeekFlg(void) {
    return MWSFLIB_GetLibWorkPtr()->workFlag;
}

int mwsfd_init_cnt[2] = {
    0, 0,
};

int mwsfd_err_mwsfdhn[2] = {
    0, 0,
};

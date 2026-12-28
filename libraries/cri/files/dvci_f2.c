// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -DDEBUG -fdata-sections
/* FILE 2 ONLY | libraries > cri > files > dvci_f2.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/dvci.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define dvCiExecHndl dvci_update_handle_from_request_state
#define dvg_ci_obj D_00203260
#include "cri/common_11.h"
#include "cri/cri_srd_2.h"
#include "cri/dvci_sub.h"
#include "cri/structs_2.h"
#include "cri/svm_2.h"
#include "cri/libcdvd_2.h"

void dvCiExecHndl(DVG_CI dvg_ci);

extern void (*dvg_ci_err_func)(void*, const Char8*, void*);

extern void* dvg_ci_err_obj;


extern DVG_CI_OBJ dvg_ci_obj[DVG_CI_MAX_OBJ];

Sint32 dvci_execserver_enter_flg = 0;

/* Hands an error message to the function the application registered, if any. */
// src: SF3 src/anniversary/cri/libadxe/dvci.c dvci_call_errfn
void dvci_call_errfn(void* obj, const Char8* msg)  {
    if (dvg_ci_err_func != NULL) {
        dvg_ci_err_func(dvg_ci_err_obj, msg, obj);
    }
}

/* Moves every open disc file handle on one step; does nothing when it is already running. */
// src: SF3 src/anniversary/cri/libadxe/dvci.c dvCiExecServer
void dvCiExecServer()  {
    DVG_CI dvg_ci;
    Sint32 i;

    if (SVM_TestAndSet(&dvci_execserver_enter_flg) == 0) {
        return;
    }

    for (i = 0; i < DVG_CI_MAX_OBJ; i++) {
        dvg_ci = &dvg_ci_obj[i];

        if (dvg_ci->used == 1) {
            dvCiExecHndl(dvg_ci);
        }
    }

    dvci_execserver_enter_flg = 0;
}

extern char D_00225468[];

/* Returns a handle's status; reports an error and returns 0 without a handle. */
// src: SF3 src/anniversary/cri/libadxe/dvci.c dvCiGetStat
Sint32 dvCiGetStat(DVG_CI handl)  {
    if (handl == NULL) {
        dvci_call_errfn(handl, D_00225468 /* "E0092912:handl is null." */);
        return 0;
    }

    return handl->stat;
}

void dvCiEntryErrFunc();
void dvCiGetFileSize();
void dvCiOpen();
void dvCiClose();
void dvCiSeek();
void dvCiTell();
void dvCiReqRd();
void dvCiStopTr();
void dvCiGetSctLen();
void dvCiGetNumTr();
void dvCiIsExistFile();
void dvCiOptFn1();
unsigned int dvci_vtbl[26] = {
    (unsigned int)dvCiExecServer, (unsigned int)dvCiEntryErrFunc, (unsigned int)dvCiGetFileSize,
    0x00000000U, (unsigned int)dvCiOpen, (unsigned int)dvCiClose, (unsigned int)dvCiSeek,
    (unsigned int)dvCiTell, (unsigned int)dvCiReqRd, 0x00000000U, (unsigned int)dvCiStopTr,
    (unsigned int)dvCiGetStat, (unsigned int)dvCiGetSctLen, 0x00000000U, (unsigned int)dvCiGetNumTr,
    0x00000000U, (unsigned int)dvCiIsExistFile, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, (unsigned int)dvCiOptFn1, 0x00000000U,
};

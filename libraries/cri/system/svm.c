// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > system > svm.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/svm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define svm_cberr svm_err_func
#define svm_cblock svm_lock_func
#define svm_cbunlock svm_unlock_func
#define svm_init_cnt svm_init_level
#define svm_svr_busy svm_svr_exec_flag
#define svm_tas_func svm_tas_fptr
#include "cri/string_2.h"
#include "cri/svm.h"
#include "libc/newlib_stdio.h"
#define SVM_SVTYPE_NUM 8
#define SVM_SVR_NUM 6
#define SVM_BDR_NUM 8
#define SVM_ERRMSG_LEN 128

extern enum SvmLockType {
    SVM_LOCK_NONE = 0,
    SVM_LOCK = 1,
    SVM_LOCK_VAR = 2,
    SVM_LOCK_RSC = 3,
    SVM_LOCK_DEV = 4,
    SVM_LOCK_ETC = 5,
    SVM_LOCK_USR = 1000
};

typedef struct SvmSvr {
    SvmSvrFunc func;
    void *obj;
} SvmSvr;

typedef struct SvmCb {
    SvmFunc func;
    void *obj;
} SvmCb;

typedef struct SvmErrCb {
    SvmErrFunc func;
    void *obj;
} SvmErrCb;

extern volatile int svm_init_cnt;

extern volatile int svm_lock_level;

extern volatile int svm_lock_type;

extern int svm_exec_cnt[SVM_SVTYPE_NUM];

extern int svm_svr_busy[SVM_SVTYPE_NUM];

extern char svm_errmsg[SVM_ERRMSG_LEN];

extern SvmSvr svm_svr[SVM_SVTYPE_NUM][SVM_SVR_NUM];

extern SvmCb svm_bdr[SVM_BDR_NUM];

extern SvmCb svm_cblock;

extern SvmCb svm_cbunlock;

extern SvmErrCb svm_cberr;

extern SvmTasFunc svm_tas_func;

extern char svm_unlock_type_miss_match[];

extern char svm_itoa_separator[];

extern char SVM_SetCbSvr_too_many_server_function[];

extern char SVM_DelCbSvr_illegal_id[];

extern char SVM_SetCbSvrId_illegal_id[];

extern char SVM_SetCbSvrId_illegal_svtype[];

extern char SVM_SetCbSvrId_over_write_callback_function[];

extern char SVM_ExecSvrFuncId_illegal_id[];

extern char SVM_ExecSvrFuncId_illegal_svtype[];

void svm_reset_variable(void);

// src: DW4 src/cri/svm.c svm_lock
void svm_lock(int type)  {
    if (svm_cblock.func != 0) {
        svm_cblock.func(svm_cblock.obj);
        if (svm_lock_level == 0) {
            svm_lock_type = type;
        }
        svm_lock_level++;
    }
}

// src: DW4 src/cri/svm.c svm_unlock
void svm_unlock(int type)  {
    if (svm_cbunlock.func != 0) {
        svm_lock_level--;
        if (svm_lock_level == 0) {
            if (svm_lock_type != type) {
                SVM_CallErr(svm_unlock_type_miss_match, svm_lock_type, type);
            }
            svm_lock_type = SVM_LOCK_NONE;
        }
        svm_cbunlock.func(svm_cbunlock.obj);
    }
}

void SVM_Lock(void);

// src: DW4 src/cri/svm.c SVM_Unlock
void SVM_Unlock(void)  {
    svm_unlock(SVM_LOCK);
}

// src: DW4 src/cri/svm.c SVM_LockVar
void SVM_LockVar(void)  {
    svm_lock(SVM_LOCK_VAR);
}

// src: DW4 src/cri/svm.c SVM_LockSync
void SVM_LockSync(void)  {
    svm_lock(SVM_LOCK_RSC);
}

// src: DW4 src/cri/svm.c SVM_UnlockSync
void SVM_UnlockSync(void)  {
    svm_unlock(SVM_LOCK_RSC);
}

// src: DW4 src/cri/svm.c SVM_UnlockDev
void SVM_UnlockDev(void) __asm__("SVM_UnlockRsc");

void SVM_UnlockDev(void)  {
    svm_unlock(SVM_LOCK_DEV);
}

// src: DW4 src/cri/svm.c SVM_UnlockThrd
void SVM_UnlockThrd(void)  {
    svm_unlock(SVM_LOCK_ETC);
}

// src: DW4 src/cri/svm.c SVM_UnlockUsr
void SVM_UnlockUsr(void)  {
    svm_unlock(SVM_LOCK_USR);
}

// src: DW4 src/cri/svm.c SVM_GetLockType
int SVM_GetLockType(void)  {
    return svm_lock_type;
}

// src: DW4 src/cri/svm.c SVM_CallErr
void SVM_CallErr(const char *format, ...)  {
    va_list args;

    memset(svm_errmsg, 0, sizeof(svm_errmsg));
    va_start(args, format);
    vsprintf(svm_errmsg, format, args);
    if (svm_cberr.func != 0) {
        svm_cberr.func(svm_cberr.obj, svm_errmsg);
    }
    va_end(args);
}

// src: DW4 src/cri/svm.c SVM_CallErr1
void SVM_CallErr1(const char *msg)  {
    strncpy(svm_errmsg, msg, sizeof(svm_errmsg) - 1);
    if (svm_cberr.func != 0) {
        svm_cberr.func(svm_cberr.obj, svm_errmsg);
    }
}

// src: DW4 src/cri/svm.c SVM_CallErr2
void SVM_CallErr2(const char *msg1, const char *msg2)  {
    strncpy(svm_errmsg, msg1, sizeof(svm_errmsg) - 1);
    strncat(svm_errmsg, msg2, sizeof(svm_errmsg) - 1);
    if (svm_cberr.func != 0) {
        svm_cberr.func(svm_cberr.obj, svm_errmsg);
    }
}

void SVM_ItoA(long value, char *buf, long size);

/* Writes "<value1> <value2>"; the second number is limited by a size of 4 less what is written. */
// src: DW4 src/cri/svm.c SVM_ItoA2
void SVM_ItoA2(long value1, long value2, char *buf, long size)  {
    char *end;

    SVM_ItoA(value1, buf, size);
    strncat(buf, svm_itoa_separator, (int)size - strlen(buf) - 1);
    end = buf + strlen(buf);
    SVM_ItoA(value2, end, 4 - strlen(buf));
}

/* Registers a server function in the first free slot of its type; returns the slot or -1. */
// src: DW4 src/cri/svm.c SVM_SetCbSvr
int SVM_SetCbSvr(int svtype, SvmSvrFunc func, void *obj)  {
    int id;

    SVM_Lock();
    for (id = 0; id < SVM_SVR_NUM; id++) {
        SvmSvr *svr = &svm_svr[svtype][id];

        if (svr->func == 0) {
            svr->func = func;
            svr->obj = obj;
            break;
        }
    }
    if (id == SVM_SVR_NUM) {
        SVM_CallErr1(SVM_SetCbSvr_too_many_server_function);
    }
    SVM_Unlock();
    return id == SVM_SVR_NUM ? -1 : id;
}

// src: DW4 src/cri/svm.c SVM_DelCbSvr
void SVM_DelCbSvr(int svtype, unsigned int id)  {
    if (id >= SVM_SVR_NUM) {
        SVM_CallErr1(SVM_DelCbSvr_illegal_id);
    }
    SVM_Lock();
    svm_svr[svtype][id].func = 0;
    svm_svr[svtype][id].obj = 0;
    SVM_Unlock();
}

// src: DW4 src/cri/svm.c SVM_SetCbSvrId
void SVM_SetCbSvrId(int svtype, unsigned int id, SvmSvrFunc func, void *obj)  {
    SvmSvr *svr;

    if (id >= SVM_SVR_NUM) {
        SVM_CallErr1(SVM_SetCbSvrId_illegal_id);
    }
    /* the svtype check tests id */
    if (svtype < 0 || (int)id >= SVM_SVTYPE_NUM) {
        SVM_CallErr1(SVM_SetCbSvrId_illegal_svtype);
    }
    SVM_Lock();
    svr = &svm_svr[svtype][id];
    if (svr->func != 0) {
        SVM_CallErr1(SVM_SetCbSvrId_over_write_callback_function);
    }
    svr->func = func;
    svr->obj = obj;
    SVM_Unlock();
}

// src: DW4 src/cri/svm.c SVM_SetCbBdr
void SVM_SetCbBdr(int id, SvmFunc func, void *obj)  {
    SVM_Lock();
    svm_bdr[id].func = func;
    svm_bdr[id].obj = obj;
    SVM_Unlock();
}

// src: DW4 src/cri/svm.c SVM_GotoSvrBorder
void SVM_GotoSvrBorder(int id)  {
    if (svm_bdr[id].func != 0) {
        svm_bdr[id].func(svm_bdr[id].obj);
    }
}

// src: DW4 src/cri/svm.c SVM_SetCbErr
void SVM_SetCbErr(SvmErrFunc func, void *obj)  {
    SVM_Lock();
    svm_cberr.func = func;
    svm_cberr.obj = obj;
    SVM_Unlock();
}

// src: DW4 src/cri/svm.c SVM_SetCbLock
void SVM_SetCbLock(SvmFunc func, void *obj)  {
    svm_cblock.func = func;
    svm_cblock.obj = obj;
}

// src: DW4 src/cri/svm.c SVM_SetCbUnlock
void SVM_SetCbUnlock(SvmFunc func, void *obj)  {
    svm_cbunlock.func = func;
    svm_cbunlock.obj = obj;
}

/* Runs every server function of a type, flagging the type busy around each; returns their results
 * or-ed together. */
// src: DW4 src/cri/svm.c SVM_ExecSvrFunc
int SVM_ExecSvrFunc(int svtype)  {
    SvmSvr *svr;
    int busy;
    int id;

    busy = 0;
    svr = svm_svr[svtype];
    for (id = 0; id < SVM_SVR_NUM; id++, svr++) {
        if (svr->func != 0) {
            svm_svr_busy[svtype] = 1;
            busy |= svr->func(svr->obj);
            svm_svr_busy[svtype] = 0;
        }
    }
    svm_exec_cnt[svtype]++;
    return busy;
}

// src: DW4 src/cri/svm.c SVM_ExecSvrFuncId
int SVM_ExecSvrFuncId(int svtype, unsigned int id)  {
    SvmSvr *svr;
    int busy;

    busy = 0;
    if (id >= SVM_SVR_NUM) {
        SVM_CallErr1(SVM_ExecSvrFuncId_illegal_id);
    }
    /* the svtype check tests id */
    if (svtype < 0 || (int)id >= SVM_SVTYPE_NUM) {
        SVM_CallErr1(SVM_ExecSvrFuncId_illegal_svtype);
    }
    svr = &svm_svr[svtype][id];
    if (svr->func != 0) {
        busy = svr->func(svr->obj);
    }
    return busy;
}

// src: DW4 src/cri/svm.c SVM_ExecSvrVint
int SVM_ExecSvrVint(void)  {
    return SVM_ExecSvrFunc(SVM_SVTYPE_VINT);
}

// src: DW4 src/cri/svm.c SVM_ExecSvrUsrVsync
int SVM_ExecSvrUsrVsync(void)  {
    return SVM_ExecSvrFunc(SVM_SVTYPE_USRVSYNC);
}

// src: DW4 src/cri/svm.c SVM_ExecSvrVsync
int SVM_ExecSvrVsync(void)  {
    return SVM_ExecSvrFunc(SVM_SVTYPE_VSYNC);
}

// src: DW4 src/cri/svm.c SVM_ExecSvrVsync1
int SVM_ExecSvrVsync1(void)  {
    return SVM_ExecSvrFunc(SVM_SVTYPE_FSVSYNC);
}

// src: DW4 src/cri/svm.c SVM_ExecSvrFs
int SVM_ExecSvrFs(void)  {
    return SVM_ExecSvrFunc(SVM_SVTYPE_FS);
}

// src: DW4 src/cri/svm.c SVM_ExecSvrMain
int SVM_ExecSvrMain(void)  {
    return SVM_ExecSvrFunc(SVM_SVTYPE_MAIN);
}

// src: DW4 src/cri/svm.c SVM_ExecSvrMwIdle
int SVM_ExecSvrMwIdle(void)  {
    return SVM_ExecSvrFunc(SVM_SVTYPE_MWIDLE);
}

// src: DW4 src/cri/svm.c SVM_ExecSvrUsrIdle
int SVM_ExecSvrUsrIdle(void)  {
    return SVM_ExecSvrFunc(SVM_SVTYPE_USRIDLE);
}

/* matching construct: hand search — the bounds test and the element address are computed before the branch, as retail does */
// src: DW4 src/cri/svm.c SVM_GetExecCount
int SVM_GetExecCount(int svtype)  {
    int ok = (unsigned int)svtype < 7;
    int *p = &svm_exec_cnt[svtype];
    if (ok) {
        return *p;
    }
    return 0;
}

void svm_reset_variable(void);

// src: DW4 src/cri/svm.c SVM_Init
void SVM_Init(void)  {
    if (svm_init_cnt == 0) {
        svm_reset_variable();
    }
    svm_init_cnt++;
}

/* Sets *flag to 1 and returns 1 if it was not 1 already, through the host's function when one is set. */
// src: DW4 src/cri/svm.c SVM_TestAndSet
int SVM_TestAndSet(int *flag)  {
    int old;
    int ret;

    if (svm_tas_func != 0) {
        ret = svm_tas_func(flag);
    } else {
        SVM_Lock();
        old = *flag;
        *flag = 1;
        ret = old != 1;
        SVM_Unlock();
    }
    return ret;
}

int SVM_SetCbTestAndSet(SvmTasFunc func);

/* Only clears a function that is not set, so it changes nothing. */
// src: DW4 src/cri/svm.c SVM_DelCbTestAndSet
void SVM_DelCbTestAndSet(void)  {
    SVM_SetCbTestAndSet(0);
}

void SVM_Lock(void) {
    svm_lock(1);
}

void SVM_LockRsc(void) {
    svm_lock(4);
}

void SVM_LockThrd(void) {
    svm_lock(5);
}

void SVM_LockEtc(void) {
    svm_lock(1000);
}

void SVM_UnlockVar(void) {
    svm_unlock(2);
}

// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > mpeg video > mps.c */
/* CRI stream splitter (MPS): starting the library, its handles and its errors.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mps.c. */
#include "cri/mps.h"

extern MpsHn *mps_curhn;
extern MpsWork *mps_work;
void MPSLIB_InitErrInf(MpsErr *err);
extern char *volatile mpslib_version_dummy; /* match: as a plain pointer its store lands after the byte's load */
extern unsigned char D_00220228[];            /* 4 in this build; anything else and MPS_Init jumps to -1 */
void MPSGET_Init(void);

/* Starts the MPEG system demultiplexer for up to nhn handles in work. */
// src: DW4 src/cri/mps.c MPS_Init
int MPS_Init(int nhn, MpsWork *work) {
    int result;

    mpslib_version_dummy = MPS_GetVersionStr();
    if (D_00220228[0] != 4) {
        for (;;) {
            ((void (*)(void))-1)();
        }
    }
    result = mpslib_InitLibWork(nhn, work);
    if (result != 0) {
        return result;
    }
    mpsutl_Init();
    MPSGET_Init();
    return 0;
}

/* Clears an error record. */
// src: DW4 src/cri/mps.c mpslib_InitErr
void mpslib_InitErr(MpsErr *err) {
    MPSLIB_InitErrInf(err);
}

/* Takes the error function out of an error record and clears its code. */
// src: DW4 src/cri/mps.c MPSLIB_InitErrInf
void MPSLIB_InitErrInf(MpsErr *err) {
    err->fn = 0;
    err->obj = 0;
    err->code = 0;
}

int mpslib_SetErrSub(MpsErr *err, int code);

/* Records an error in the handle, or in the library without one; returns the code. */
// src: DW4 src/cri/mps.c MPSLIB_SetErr
int MPSLIB_SetErr(MpsHn *mps, int code) {
    if (mps == 0) {
        mpslib_SetErrSub(&mps_work->err, code);
    } else {
        mpslib_SetErrSub(&mps->err, code);
    }
    return code;
}

/* Records code and, when it is an error, calls the error callback; returns the callback's result. */
// src: DW4 src/cri/mps.c mpslib_SetErrSub
int mpslib_SetErrSub(MpsErr *err, int code) {
    err->code = code;
    if (code != 0) {
        code = (int)err->fn;
        if (code != 0) {
            code = err->fn(err->obj);
        }
    }
    return code;
}

void mpslib_SetErrFnSub(MpsErr *err, MpsErrFn fn, void *obj);

/* Sets the error callback of a handle, or the library's for a null handle. */
// src: DW4 src/cri/mps.c MPS_SetErrFn
int MPS_SetErrFn(MpsHn *mps, MpsErrFn fn, void *obj) {
    if (mps == 0) {
        mpslib_SetErrFnSub(&mps_work->err, fn, obj);
    } else {
        if (MPSLIB_CheckHn(mps) != 0) {
            return MPSLIB_SetErr(0, 0xFF020101);
        }
        mpslib_SetErrFnSub(&mps->err, fn, obj);
    }
    return 0;
}

/* Registers an error function and its argument in an error record. */
// src: DW4 src/cri/mps.c mpslib_SetErrFnSub
void mpslib_SetErrFnSub(MpsErr *err, MpsErrFn fn, void *obj) {
    err->fn = fn;
    err->obj = obj;
}

/* Copies the error record of a handle, or the library's without one. */
// src: DW4 src/cri/mps.c MPS_GetErrInf
int MPS_GetErrInf(MpsHn *mps, MpsErr *out) {
    if (mps == 0) {
        *out = mps_work->err;
    } else {
        if (MPSLIB_CheckHn(mps) != 0) {
            return MPSLIB_SetErr(0, 0xFF020102);
        }
        *out = mps->err;
    }
    return 0;
}

/* Makes mps the current handle; -1 for a null or free handle. */
// src: DW4 src/cri/mps.c MPSLIB_CheckHn
int MPSLIB_CheckHn(MpsHn *mps) {
    mps_curhn = mps;
    if (mps == 0) {
        return -1;
    }
    return mps->stat != MPS_HN_FREE ? 0 : -1;
}

MpsHn *mpslib_SearchFreeHn(void);
MpsHn *mpslib_InitHn(MpsHn *mps);

/* Takes a free handle and sets it up; 0 when all are taken. */
// src: DW4 src/cri/mps.c MPS_Create
MpsHn *MPS_Create(void) {
    MpsHn *mps = mpslib_SearchFreeHn();

    if (mps != 0) {
        return mpslib_InitHn(mps);
    }
    return 0;
}

/* Marks every field of a system header record as not read yet (-1). */
// src: DW4 src/cri/mps.c mpslib_InitSys
void mpslib_InitSys(MpsSysHd *sysHd) {
    sysHd->headerLength = -1;
    sysHd->rateBound = -1;
    sysHd->audioBound = -1;
    sysHd->videoBound = -1;
    sysHd->fixedFlag = -1;
    sysHd->cspsFlag = -1;
    sysHd->audioLockFlag = -1;
    sysHd->videoLockFlag = -1;
}

/* Gives a handle back. */
// src: DW4 src/cri/mps.c MPS_Destroy
int MPS_Destroy(MpsHn *mps) {
    if (MPSLIB_CheckHn(mps) != 0) {
        return MPSLIB_SetErr(0, 0xFF020103);
    }
    mps->stat = MPS_HN_FREE;
    return 0;
}

unsigned char D_00220228[8] = {
    4, 3, 2, 1, 0, 0, 0, 0,
};

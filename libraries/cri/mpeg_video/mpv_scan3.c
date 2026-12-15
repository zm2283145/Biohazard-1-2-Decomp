// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpv_scan3.c */
/* CRI MPV movie decoder: starting the library, a handle's buffers and the conditions.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpv.c. */
#define mpv_InitLibErr MPVERR_Init
#define mpv_ReportError MPVERR_SetCode
#include "cri/mpv_ob.h" /* Outbreak's layout */

extern char cri_mpv_version[];
extern char *volatile mpv_version_ptr;
extern MpvLib mpv_lib;
extern unsigned char *mpv_clamp;
void MPV_MbCbFn(void);
void mpvlib_SetCondAll(int no, int value);
void mpv_InitLower(void);
int MPVLIB_ConvOix(int flags);
void mpvlib_ChkCacheMode(void);
void mpv_InitClampTable(unsigned char *copy);
void mpvlib_InitObjTbl(void);
void mpv_InitHw(MpvPool *pool);
void mpvlib_InitWork(int nhn, char *work);
int mpvlib_ChkFatal(void);

/* Starts the library for up to count handles in work; hangs on a failed self-check, except for the one that gives
   0xFF03FF05. */
// src: DW4 src/cri/mpv.c MPV_Init
int MPV_Init(int count, void *work) {
    int result;
    MpvPool *pool;

    mpv_version_ptr = cri_mpv_version;
    result = mpvlib_ChkFatal();
    if (result != 0) {
        if (result != 0xFF03FF05) {
            for (;;) {
            }
        }
        return result;
    }
    mpvlib_ChkCacheMode();
    mpvlib_InitWork(count, (char *)MPVLIB_ConvOix((int)work));
    pool = mpv_lib.pool;
    mpv_InitLibErr();
    mpv_InitClampTable(pool->clamp);
    mpvlib_InitObjTbl();
    mpv_InitHw(pool);
    mpv_InitLower();
    return 0;
}

/* Points a handle at the buffers all handles share. */
// src: DW4 src/cri/mpv.c mpv_BindHnBuffers
void mpv_BindHnBuffers(MpvHn *hn) {
    MpvPool *pool = mpv_lib.pool;

    hn->mbBuf = pool->mb;
    hn->blkBuf = pool->blk;
    hn->dctBuf = pool->dct;
    hn->clampY = mpv_clamp;
    hn->clampC = mpv_clamp;
}

/* Sets condition no of a handle, or without a handle the default and that of every handle in use. The callback
   condition gets an empty function instead of 0. */
// src: DW4 src/cri/mpv.c MPV_SetCond
int MPV_SetCond(MpvHn *hn, int no, int value) {
    int *cond;

    if (no == MPV_COND_CBFN && value == 0) {
        value = (int)MPV_MbCbFn;
    }
    if (hn == 0) {
        mpvlib_SetCondAll(no, value);
        cond = mpv_lib.cond;
    } else {
        if (MPVLIB_CheckHn(hn) != 0) {
            return mpv_ReportError(0, 0xFF030202);
        }
        cond = hn->cond;
    }
    cond[no] = value;
    return 0;
}


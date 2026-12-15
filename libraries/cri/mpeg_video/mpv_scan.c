// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpv_scan.c */
/* CRI MPV movie decoder: its table of handles.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpv.c. */
#include "cri/mpv_ob.h" /* Outbreak's layout */

extern MpvLib mpv_lib;
void MPVM2V_Finish(void);
M2vObj *MPVM2V_Create(MpvHn *hn);
void MPVM2V_Destroy(MpvHn *hn);
int MPVERR_SetCode(MpvHn *mpv, int code);
void mpvlib_FreeLc(void *p, int size);
void mpvlib_AllocLc(void *p, int size);
MpvHn *mpvlib_SearchFreeHn(void);
MpvHn *mpvlib_InitHn(MpvHn *hn);

/* Marks every handle as free. */
// src: DW4 src/cri/mpv.c mpvlib_InitObjTbl
void mpvlib_InitObjTbl(void) {
    MpvHn *hn = mpv_lib.hn;
    int nhn = mpv_lib.nhn;
    int i;

    for (i = 0; i < nhn; i++, hn++) {
        hn->stat = MPV_HN_FREE;
    }
}

/* Ends the library, its MPEG-2 decoder first. */
// src: DW4 src/cri/mpv.c MPV_Finish
void MPV_Finish(void) {
    MPVM2V_Finish();
    mpvlib_FreeLc(mpv_lib.pool, MPV_POOL_SIZE);
}

/* Takes a free handle, sets it up and gives it an MPEG-2 decoder of its own; 0 when all are taken. */
// src: DW4 src/cri/mpv.c MPV_Create
MpvHn *MPV_Create(void) {
    MpvHn *hn;

    hn = mpvlib_SearchFreeHn();
    if (hn == 0) {
        return 0;
    }
    mpvlib_AllocLc(hn, MPV_HN_SIZE);
    hn = mpvlib_InitHn(hn);
    hn->lower = MPVM2V_Create(hn);
    return hn;
}

/* A free handle, 0 when all are taken. */
// src: DW4 src/cri/mpv.c mpvlib_SearchFreeHn
MpvHn *mpvlib_SearchFreeHn(void) {
    MpvHn *hn = mpv_lib.hn;
    int nhn = mpv_lib.nhn;
    int i;

    for (i = 0; i < nhn; i++, hn++) {
        if (hn->stat == MPV_HN_FREE) {
            return hn;
        }
    }
    return 0;
}

/* Ends a handle's MPEG-2 decoder and gives the handle back. */
// src: DW4 src/cri/mpv.c MPV_Destroy
int MPV_Destroy(MpvHn *hn) {
    if (MPVLIB_CheckHn(hn) != 0) {
        return MPVERR_SetCode(0, 0xFF030201);
    }
    MPVM2V_Destroy(hn);
    mpvlib_FreeLc(hn, MPV_HN_SIZE);
    hn->stat = MPV_HN_FREE;
    return 0;
}

/* Empty in this build. */
// src: DW4 src/cri/mpv.c mpvlib_FreeLc
void mpvlib_FreeLc(void *p, int size) {
}

/* Sets condition no in every handle in use. */
// src: DW4 src/cri/mpv.c mpvlib_SetCondAll
void mpvlib_SetCondAll(int no, int value) {
    MpvHn *hn = mpv_lib.hn;
    int nhn = mpv_lib.nhn;
    int i;

    for (i = 0; i < nhn; i++, hn++) {
        if (hn->stat == MPV_HN_USED) {
            hn->cond[no] = value;
        }
    }
}


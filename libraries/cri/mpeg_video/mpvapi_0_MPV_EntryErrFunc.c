// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpvapi_0_MPV_EntryErrFunc.c */
/* CRI MPV movie decoder: a handle's error function and error record.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c. */
#define mpv_ReportError MPVERR_SetCode
#include "cri/mpv_ob.h" /* Outbreak's layout */

/* Registers a handle's error function and its argument. */
// src: DW4 src/cri/mpvapi.c MPV_EntryErrFunc
void MPV_SetErrFunc(MpvHn *mpv, int (*fn)(void *arg), void *arg) {
    MpvErrObj *err;

    if (MPVLIB_CheckHn(mpv) != 0) {
        mpv_ReportError(0, 0xFF030203);
        return;
    }
    err = &mpv->err;
    err->fn = fn;
    err->arg = arg;
}

/* Copies a handle's error record. */
/* likely: MPV_GetErrInf (high; m2v_GetErrInf's code on the MPV handle) */
int MPV_copy_handle_error_record_20_bytes_candidate(MpvHn *mpv, MpvErrObj *inf) {
    int err = MPVLIB_CheckHn(mpv);

    if (err != 0) {
        return mpv_ReportError(0, 0xFF030204);
    }
    *inf = mpv->err;
    return err;
}

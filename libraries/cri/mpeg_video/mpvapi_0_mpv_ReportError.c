// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpvapi_0_mpv_ReportError.c */
/* CRI MPV movie decoder: reporting an error.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c. */
#define mpv_err_global mpverrinf
#include "cri/mpv_ob.h" /* Outbreak's layout */

int mpv_CallErrFn(MpvErrObj *err, int code);

/* Records an error in the handle, or in the library without one, and returns the code. */
// src: DW4 src/cri/mpvapi.c mpv_ReportError
int MPVERR_SetCode(MpvHn *mpv, int code) {
    if (mpv == 0) {
        mpv_CallErrFn(&mpv_err_global, code);
    } else {
        mpv_CallErrFn(&mpv->err, code);
    }
    return code;
}

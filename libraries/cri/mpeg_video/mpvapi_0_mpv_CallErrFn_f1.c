// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > mpeg video > mpvapi_0_mpv_CallErrFn_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/mpv.h"

/* Records code and, when it is an error, calls the error callback; returns the callback's result. */
/* match: code also holds the callback while it is tested; a direct test of err->fn gives other registers. */
// src: DW4 src/cri/mpvapi.c mpv_CallErrFn
int mpv_CallErrFn(MpvErrObj *err, int code)  {
    err->code = code;
    if (code != 0) {
        code = (int)err->fn;
        if (code != 0) {
            code = err->fn(err->arg);
        }
    }
    return code;
}

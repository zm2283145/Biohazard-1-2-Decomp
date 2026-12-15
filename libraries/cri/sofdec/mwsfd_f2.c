// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > mwsfd_f2.c */
/* CRI Sofdec player: the last error.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfd.c. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

/* The movie library's last error code. */
// src: DW4 src/cri/mwsfd.c MWSFD_GetErrCode
int MWSFD_GetErrCode(void) {
    return MWSFLIB_GetLibWorkPtr()->errCode;
}

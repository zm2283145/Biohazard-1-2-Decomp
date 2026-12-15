// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > adxt_9.c */
/* CRI M2V movie decoder hooks: the buffer the stream needs.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/m2v_ob.h" /* Outbreak's layout */

extern void (*m2vapi_GetVbvBufSiz)(M2vObj *hn, int *vbv_size, int *vbv_delay, int *reserved);

/* Gives the buffer size and delay the movie needs, when the M2V decoder is installed. */
// src: DW4 src/cri/adxt.c ADXT_DetachAhx
void M2V_GetVbvBufSiz(M2vObj *hn, int *vbv_size, int *vbv_delay, int *reserved) {
    if (m2vapi_GetVbvBufSiz != 0) {
        m2vapi_GetVbvBufSiz(hn, vbv_size, vbv_delay, reserved);
    }
}

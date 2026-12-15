// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > adxt_5.c */
/* CRI M2V movie decoder hooks: the user data of a picture.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/m2v_ob.h" /* Outbreak's layout */

extern void (*m2vapi_GetPicUsr)(M2vObj *hn, char **buf, int *size);

/* Gives the user data of the picture and its size, when the M2V decoder is installed. */
// src: DW4 src/cri/adxt.c ADXT_DetachAhx
void M2V_GetPicUsr(M2vObj *hn, char **buf, int *size) {
    if (m2vapi_GetPicUsr != 0) {
        m2vapi_GetPicUsr(hn, buf, size);
    }
}

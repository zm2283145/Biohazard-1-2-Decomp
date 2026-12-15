// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > adxt_4.c */
/* CRI Sofdec: the user data buffer of the M2V movie decoder, ending the memory input.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/m2v_ob.h" /* Outbreak's layout */

extern void (*m2vapi_SetPicUsrBuf)(M2vObj *hn, char *buf, int size);

/* Sets the buffer for the user data of a picture, when the M2V decoder is installed. */
// src: DW4 src/cri/adxt.c ADXT_DetachAhx
void M2V_SetPicUsrBuf(M2vObj *hn, char *buf, int size) {
    if (m2vapi_SetPicUsrBuf != 0) {
        m2vapi_SetPicUsrBuf(hn, buf, size);
    }
}

/* Memory input element: nothing to end. */
// src: DW4 src/cri/adxt.c ADXT_GetDrctLvl
int SFMEM_Finish(void) {
    return 0;
}

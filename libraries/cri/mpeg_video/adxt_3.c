// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > adxt_3.c */
/* CRI Sofdec: a user data stream of the M2V movie decoder, leaving the critical section, starting the memory input.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/m2v_ob.h" /* Outbreak's layout */
#include "cri/adx_ps2.h"

extern void (*m2vapi_SetUsrSj)(M2vObj *hn, int no, struct SfdSj *sj, M2vUsrDatFn fn, void *obj);

/* Sets the joint sj and the function fn for user data no, when the M2V decoder is installed. */
// src: DW4 src/cri/adxt.c ADXT_DetachAhx
void M2V_SetUsrSj(M2vObj *hn, int no, struct SfdSj *sj, M2vUsrDatFn fn, void *obj) {
    if (m2vapi_SetUsrSj != 0) {
        m2vapi_SetUsrSj(hn, no, sj, fn, obj);
    }
}

/* Leaves the critical section. */
// src: DW4 src/cri/adxt.c ADXT_GetOutMode
void SFLIB_UnlockCs(int *cs) {
    ADXM_Unlock();
}

/* Memory input element: nothing to start. */
// src: DW4 src/cri/adxt.c ADXT_GetDrctLvl
int SFMEM_Init(void) {
    return 0;
}

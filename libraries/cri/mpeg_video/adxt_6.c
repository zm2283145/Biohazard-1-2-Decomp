// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > adxt_6.c */
/* CRI M2V movie decoder hooks: reading the picture headers.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/sj.h"

typedef struct M2vObj M2vObj;

extern void (*m2vapi_DecodePicAtr)(M2vObj *hn, struct SfdSj *sj);

/* Reads the headers up to the next picture from the stream sj, when the M2V decoder is installed. (DW4's header
   gives it an int result; no caller here uses one, and without the decoder none is set.) */
// src: DW4 src/cri/adxt.c ADXT_DetachAhx
void M2V_DecodePicAtr(M2vObj *hn, struct SfdSj *sj) {
    if (m2vapi_DecodePicAtr != 0) {
        m2vapi_DecodePicAtr(hn, sj);
    }
}

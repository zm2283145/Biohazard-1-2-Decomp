// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpvapi_0_MPV_SkipFrmSj.c */
/* CRI M2V movie decoder: going to the next picture in a stream joint. DW4's MPV decoder has the same code.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c. */
#include "cri/mpv.h"

// src: DW4 src/cri/mpvapi.c MPV_SkipFrmSj

/* Skips data in a stream joint up to the next picture, group, sequence header or sequence end. */
int m2v_SkipFrm(M2vObj *hn, SfdSj *sj) {
    int code;
    int kind;

    if (M2VLIB_CheckHn(hn) != 0) {
        return M2VERR_SetCode(0, 0xFF03020A);
    }
    code = 0xFF030305;
    for (;;) {
        kind = MPV_GoNextDelimSj(sj);
        if (kind == 0) {
            break;
        }
        if (kind & 0xCC) {
            code = 0;
            break;
        }
        if (MPV_MoveChunk(sj, 1, 4) != 4) {
            break;
        }
    }
    return M2VERR_SetCode(hn, code);
}

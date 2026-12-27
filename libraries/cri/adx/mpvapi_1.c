// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > mpvapi_1.c */
/* CRI MPV movie decoder: going to the next picture in a stream joint; and a call of PS2RNA, the CRI sound output.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c. */
#include "cri/mpv.h"

extern char D_0021F630[]; /* "PS2RNA_SetTotalNumSmpl: not implemented\n" */
void scePrintf(const char *fmt, ...);
int MPVERR_SetCode(MpvHn *mpv, int code);

#ifndef VERSION_F2
char D_0021F630[48] = {
    "\120\123\062\122\116\101\137\123\145\164\124\157\164\141\154\116\165\155\123\155"
    "\160\154\072\040\156\157\164\040\151\155\160\154\145\155\145\156\164\145\144\012"
};
#endif

/* Only prints that it is not implemented. DW4's mpv_InitLibErr has the same code. */
// src: DW4 src/cri/mpvapi.c mpv_InitLibErr
void PS2RNA_SetTotalNumSmpl(void) {
    scePrintf(D_0021F630);
}

/* Skips data in a stream joint up to the next picture, group, sequence header or sequence end. */
// src: DW4 src/cri/mpvapi.c MPV_SkipFrmSj
int MPV_SkipFrmSj(MpvHn *mpv, SfdSj *sj) {
    int code;
    int kind;

    if (MPVLIB_CheckHn(mpv) != 0) {
        return MPVERR_SetCode(0, 0xFF03020A);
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
    return MPVERR_SetCode(mpv, code);
}

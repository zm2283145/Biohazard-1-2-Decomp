// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > m2vget.c */
/* CRI M2V movie decoder: values from a stream's headers.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/m2vget.c. */
#include "cri/m2v_ob.h" /* Outbreak's layout */

/* The stream's bit rate. */
// src: DW4 src/cri/m2vget.c M2V_GetBitRate
void m2v_GetBitRate(M2vObj *hn, int *bit_rate) {
    Mpeg2Ext *h = &hn->ext;

    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, 0xFF03020D);
        return;
    }
    *bit_rate = h->bit_rate;
}

/* The size the stream asks for its input buffer (the header counts 2048s) and its delay; the third value is always
   -1. */
// src: DW4 src/cri/m2vget.c M2V_GetVbvBufSiz
void m2v_GetVbvBufSiz(M2vObj *hn, int *vbv_size, int *vbv_delay, int *reserved) {
    Mpeg2Ext *h = &hn->ext;

    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, 0xFF03020F);
        return;
    }
    *vbv_size = h->vbv_buffer_size << 11;
    *vbv_delay = h->vbv_delay;
    *reserved = -1;
}

/* The group-of-pictures flags "closed" and "broken link". */
// src: DW4 src/cri/m2vget.c M2V_GetLinkFlg
void m2v_GetLinkFlg(M2vObj *hn, int *closed_gop, int *broken_link) {
    Mpeg2Ext *h = &hn->ext;

    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, 0xFF03020E);
        return;
    }
    *closed_gop = h->closed_gop;
    *broken_link = h->broken_link;
}

/* Copies the stream's picture attributes (84 bytes) to the caller. */
// src: DW4 src/cri/m2vget.c M2V_GetPicAtr
void copy_M2V_public_metadata_record_after_handle_validation_candidate(M2vObj *hn, M2vPicAtr *picatr) {
    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, 0xFF03020C);
        return;
    }
    *picatr = hn->picatr;
}

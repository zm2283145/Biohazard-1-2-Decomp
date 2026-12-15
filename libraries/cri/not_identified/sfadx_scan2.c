// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > sfadx_scan2.c */
/* CRI Sofdec audio element (ADX): the ended marks, pausing and the header values.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfadx.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_adxt.h"

void sfadxt_WtPause(AdxtObj *adxt, SfdTst *blk, int value);

/* Queues the length of the audio, once ADXT has read it, while no length is queued. */
// src: DW4 src/cri/sfadx.c sfadxt_HeadDecCallBack
void sfadxt_HeadDecCallBack(SfdPly *h) {
    SfdTim *tim = &h->tim;
    AdxtObj *adxt = h->trn[3].hn.adxt->adxt;
    int nsmpl;
    int sfreq;
    if (tim->queue.wr == tim->queue.rd) {
        nsmpl = ADXT_GetNumSmpl(adxt);
        sfreq = ADXT_GetSfreq(adxt);
        if (nsmpl > 0 && sfreq > 0) {
            SFCON_WriteTotSmplQue(h, nsmpl, sfreq);
            return;
        }
    }
}

/* Whether the input buffer has ended. */
// src: DW4 src/cri/sfadx.c sfadxt_GetTermSrc
int sfadxt_GetTermSrc(SfdPly *h) {
    return SFBUF_GetTermFlg(h, h->trn[3].bufIn);
}

/* Whether the output buffer is marked as ended. */
// src: DW4 src/cri/sfadx.c sfadxt_GetTermDst
int sfadxt_GetTermDst(SfdPly *h) {
    return SFBUF_GetTermFlg(h, h->trn[3].bufOut[0]);
}

/* Marks whether the output buffer has ended. */
// src: DW4 src/cri/sfadx.c sfadxt_SetTermDst
void sfadxt_SetTermDst(SfdPly *h, int value) {
    SFBUF_SetTermFlg(h, h->trn[3].bufOut[0], value);
}

/* Pauses the sound or lets it go on; sound held for the start of the movie stays held. */
// src: DW4 src/cri/sfadx.c sfadxt_DoPause
void sfadxt_DoPause(SfdPly *h, int value) {
    SfdAdxCtx *ctx = h->trn[3].hn.adxt;
    SfdTst *blk = &h->tim.tst;
    AdxtObj *adxt = ctx->adxt;
    if (value != 0 || ctx->pause != 1) {
        sfadxt_WtPause(adxt, blk, value);
    }
}

/* The audio part of the seek record; 0 without a record or a header. */
// src: DW4 src/cri/sfadx.c sfadxt_GetHd
SfdRecAudio *sfadxt_GetHd(SfdPly *h) {
    SfdRec *work = h->see.rec;
    SfdAdxCtx *ctx = h->trn[3].hn.adxt;
    if (work == 0) {
        return 0;
    }
    if (ctx->noHdr > 0) {
        return 0;
    }
    return &work->audio;
}

// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxtinit.c */
/* CRI ADX player: error functions, the vertical sync and the header of movie sound.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxtinit.c. */
#include "cri/cri_adxt.h"
#include "cri/string_2.h"
#include "cri/adxerrs.h"
#include "cri/adxenc.h"

extern int adxt_vsync_cnt;
extern char adxt_enc_ibuf[1024];
extern char adxt_enc_obuf[64];

/* Passes an error of the output library on to the ADX error function. */
// src: DW4 src/cri/adxtinit.c adxini_rnaerr_cbfn
void adxini_rnaerr_cbfn(void *unused, char *message) {
    ADXERR_CallErrFunc1(message);
}

/* Passes an error of the file list library (LSC) on to the ADX error function. */
// src: DW4 src/cri/adxtinit.c adxini_lscerr_cbfn
void adxini_lscerr_cbfn(void *unused, const char *message) {
    ADXERR_CallErrFunc1(message);
}

/* Counts a vertical sync and runs the server. */
// src: DW4 src/cri/adxtinit.c ADXT_VsyncProc
void ADXT_VsyncProc(void) {
    adxt_vsync_cnt += 1;
    ADXT_ExecServer();
}

/* Puts the ADX header movie sound has into the player's input: an encoder with empty inputs writes it, and it is
   copied over. */
// src: DW4 src/cri/adxtinit.c ADXT_InsertHdrSfa
void ADXT_InsertHdrSfa(AdxtObj *adxt, int nch, int sfreq, int nsmpl) {
    SfdSj *out[2];
    SfdSjChunk ckIn;
    SfdSjChunk ckOut;
    SfdSj *in;
    SfdSj *dst;
    AdxEnc *enc;
    ADXSJE_Init();
    in = SJRBF_Create(adxt_enc_ibuf, 1024, 0);
    out[0] = SJMEM_Create(adxt_enc_obuf, 32);
    out[1] = SJMEM_Create(adxt_enc_obuf + 32, 32);
    dst = adxt->sji;
    enc = ADXSJE_Create(2, out, in);
    ADXSJE_SetConfigSfa(enc, nch, sfreq, nsmpl);
    ADXSJE_Start(enc);
    ADXSJE_ExecServer();
    in->vtbl->getChunk(in, 1, 1024, &ckIn);
    if (ckIn.len == 0) {
        for (;;) {
        }
    }
    dst->vtbl->getChunk(dst, 0, ckIn.len, &ckOut);
    if (ckOut.len < ckIn.len) {
        for (;;) {
        }
    }
    memcpy(ckOut.data, ckIn.data, ckIn.len);
    in->vtbl->putChunk(in, 0, &ckIn);
    dst->vtbl->putChunk(dst, 1, &ckOut);
    ADXSJE_Stop(enc);
    ADXSJE_Destroy(enc);
    in->vtbl->destroy(in);
    out[1]->vtbl->destroy(out[1]);
    out[0]->vtbl->destroy(out[0]);
    ADXSJE_Finish();
}

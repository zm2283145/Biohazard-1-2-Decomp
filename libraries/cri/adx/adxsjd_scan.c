// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxsjd_scan.c */
/* CRI ADX stream decoder (ADXSJD): taking and freeing a handle, ending the library and the server.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxsjd.c. */
#define adxsjd_objs adxsjd_obj
#include "cri/adxb_ob.h" /* Outbreak's layout */
#include "cri/adxsjd_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"
#include "cri/adxcrs.h"

extern AdxSjdObj adxsjd_objs[ADXSJD_MAX_OBJ];

short *adxsjd_get_wr(void *obj, int *offset, int *room, int *until_trap);
void adxsjd_clear(AdxSjdObj *sjd);

/* Clears the stream decoders. */
// src: DW4 src/cri/adxsjd.c ADXSJD_Finish
void ADXSJD_Finish(void) {
    memset(adxsjd_objs, 0, sizeof(adxsjd_objs));
}

/* Takes a free stream decoder that reads sji and writes one ring buffer joint per channel; 0 when none is free. */
// src: DW4 src/cri/adxsjd.c ADXSJD_Create
AdxSjdObj *ADXSJD_Create(SfdSj *sji, int nch, SfdSj **sjo) {
    AdxSjdObj *sjd;
    SfdSj *sj0;
    void *buf;
    int bsize;
    int xsize;
    int i;
    int ch;

    sj0 = sjo[0];
    for (i = 0; i < ADXSJD_MAX_OBJ; i++) {
        if (adxsjd_objs[i].used == 0) {
            break;
        }
    }
    if (i == ADXSJD_MAX_OBJ) {
        return 0;
    }
    sjd = &adxsjd_objs[i];
    buf = SJRBF_GetBufPtr(sj0);
    bsize = SJRBF_GetBufSize(sj0) / 2;
    xsize = SJRBF_GetXtrSize(sj0) / 2;
    sjd->adxb = ADXB_Create(nch, buf, bsize, bsize + xsize);
    if (sjd->adxb == 0) {
        return 0;
    }
    ADXB_EntryGetWrFunc(sjd->adxb, adxsjd_get_wr, sjd);
    sjd->sji = sji;
    sjd->maxnch = nch;
    for (ch = 0; ch < nch; ch++) {
        sjd->sjo[ch] = sjo[ch];
    }
    sjd->stat = ADXSJD_STAT_STOP;
    adxsjd_clear(sjd);
    sjd->dtrpfunc = 0;
    sjd->dtrpobj = 0;
    sjd->dfltfunc = 0;
    sjd->dfltobj = 0;
    sjd->used = 1;
    return sjd;
}

/* Frees a stream decoder and its block decoder. */
// src: DW4 src/cri/adxsjd.c ADXSJD_Destroy
void ADXSJD_Destroy(AdxSjdObj *sjd) {
    AdxbObj *adxb;

    if (sjd != 0) {
        adxb = sjd->adxb;
        if (adxb != 0) {
            sjd->adxb = 0;
            ADXB_Destroy(adxb);
        }
        ADXCRS_Lock();
        memset(sjd, 0, sizeof(AdxSjdObj));
        ADXCRS_Unlock();
    }
}

/* One server step of every stream decoder in use. */
// src: DW4 src/cri/adxsjd.c ADXSJD_ExecServer
void ADXSJD_ExecServer(void) {
    AdxSjdObj *sjd = adxsjd_objs;
    int i;

    for (i = ADXSJD_MAX_OBJ - 1; i >= 0; i--, sjd++) {
        if (sjd->used == 1) {
            ADXSJD_ExecHndl(sjd);
        }
    }
}

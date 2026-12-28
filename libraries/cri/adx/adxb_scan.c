// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxb_scan.c */
/* CRI ADX decoder (ADXB): starting the library, freeing a handle, reading an ADX header and the server.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxb.c. */
#define SKG_Init increment_adxb_key_module_reference_word_without_setup
#define adxb_ahx_setextfunc ahxsetextfunc
#include "cri/adxb_ob.h" /* Outbreak's layout */
#include "cri/adxdcd.h"
#include "cri/adxerrs.h"
#include "cri/skg.h"
#include "cri/string_2.h"

extern void (*adxb_ahx_setextfunc)(void *ahx, unsigned short *keys);
AdxbObj adxb_obj[16] = {0};
extern char D_0021B7E8[];
extern char D_0021B808[];

int adxb_get_key(AdxbObj *adx, unsigned char ver, unsigned char type, int nsmpl, unsigned short *k0,
                 unsigned short *k1, unsigned short *k2);

void (*ahxsetextfunc)(void *ahx, unsigned short *keys) = 0;

unsigned int adxb_def_ka[2] = { 0 };

/* Starts the expander and key parts and clears the 16 decoders. (DW4's ADXB_Finish has the same code around other
   calls.) */
// src: DW4 src/cri/adxb.c ADXB_Finish
void ADXB_Init(void) {
    ADXPD_Init();
    SKG_Init();
    memset(adxb_obj, 0, sizeof(adxb_obj));
}

/* Frees a decoder and its expander. */
// src: DW4 src/cri/adxb.c ADXB_Destroy
void ADXB_Destroy(AdxbObj *rec) {
    if (rec != 0) {
        AdxPdObj *handle = rec->xpd;
        rec->xpd = 0;
        ADXPD_Destroy(handle);
        memset(rec, 0, sizeof(*rec));
        rec->used = 0;
    }
}

/* Reads an ADX or AHX header into the decoder: the format, the keys, the history, the loop and the volume and pan.
   Returns where the data starts, 0 for a bad header and -1 for an AHX sound on a handle without an AHX decoder. */
// src: DW4 src/cri/adxb.c ADXB_DecodeHeaderAdx
int ADXB_DecodeHeaderAdx(AdxbObj *obj, unsigned char *hdr, int size) {
    unsigned short dly1[2];
    unsigned short dly2[2];
    unsigned short keys[4];
    short hdrlen;
    unsigned char ver;
    unsigned char flag;
    short k0;
    short k1;
    short k2;

    obj->hdcdflag = 1;
    if (ADX_DecodeInfo(hdr, size, &hdrlen, &obj->code, &obj->bps, &obj->blklen, &obj->nch, &obj->sfreq,
                       &obj->total_nsmpl, &obj->blknsmpl) < 0) {
        return 0;
    }
    if (obj->code >= 5) {
        if (obj->ahx == 0) {
            ADXERR_CallErrFunc2(D_0021B7E8 /* "E1060101 ADXB_DecodeHeaderAdx: " */,
                                D_0021B808 /* "can't play AHX data by this handle" */);
            return -1;
        }
        obj->bps = 8;
        obj->blklen = obj->nch * 192;
        obj->blknsmpl = 96;
        obj->fmttype = ADXB_FORMAT_AHX;
        obj->cof = 0;
        obj->nloop = 0;
        obj->lp_type = 0;
        obj->lp_ins_nsmpl = 0;
        obj->lp_spos = 0;
        obj->lp_sofst = 0;
        obj->lp_epos = 0;
        obj->lp_eofst = 0;
        obj->total_ndecsmpl = 0;
        if (ADX_DecodeInfoExVer(hdr, size, &ver, &flag) < 0) {
            return 0;
        }
        keys[0] = 0;
        if (adxb_get_key(obj, ver, flag, obj->total_nsmpl, &keys[1], &keys[2], &keys[3]) < 0) {
            return -1;
        }
        if (adxb_ahx_setextfunc != 0) {
            adxb_ahx_setextfunc(obj->ahx, keys);
        }
    } else {
        if (ADX_DecodeInfoExVer(hdr, size, &ver, &flag) < 0) {
            return 0;
        }
        if (adxb_get_key(obj, ver, flag, obj->total_nsmpl, &k0, &k1, &k2) < 0) {
            return -1;
        }
        ADXPD_SetExtPrm(obj->xpd, k0, k1, k2);
        if (ADX_DecodeInfoExADPCM2(hdr, size, &obj->cof) < 0) {
            return 0;
        }
        if (ADX_DecodeInfoExIdly(hdr, size, dly1, dly2) < 0) {
            return 0;
        }
        ADXPD_SetCoef(obj->xpd, obj->sfreq, obj->cof);
        ADXPD_SetDly(obj->xpd, dly1, dly2);
        ADX_DecodeInfoExLoop(hdr, size, &obj->lp_ins_nsmpl, &obj->nloop, &obj->lp_type, &obj->lp_spos,
                             &obj->lp_sofst, &obj->lp_epos, &obj->lp_eofst);
        ADX_DecodeInfoAinf(hdr, size, &obj->ainf_len, obj->dataid, &obj->def_outvol, obj->def_pan);
        obj->fmttype = ADXB_FORMAT_ADX;
    }
    obj->dp.nch = obj->nch;
    obj->dp.blksize = obj->blklen;
    obj->dp.blknsmpl = obj->blknsmpl;
    obj->dp.pcmbuf = obj->pcmbuf;
    obj->dp.pcmbsize = obj->pcmbsize;
    obj->dp.pcmbdist = obj->pcmbdist;
    obj->curwpos = 0;
    return hdrlen;
}

/* One server step of every decoder in use. */
// src: DW4 src/cri/adxb.c ADXB_ExecServer
void ADXB_ExecServer(void) {
    AdxbObj *slot = adxb_obj;
    int remaining = 15;

    do {
        if (slot->used == 1) {
            ADXB_ExecHndl(slot);
        }
        remaining--;
        slot++;
    } while (remaining >= 0);
}

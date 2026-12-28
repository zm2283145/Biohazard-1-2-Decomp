// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxt.c */
/* CRI ADX player: making and freeing a player, and what it plays.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#ifdef VERSION_F2   /* File 2's names for these */
#define E02080810_ADXT_StartMemIdx_parameter_error D_0021D2E0
#define E8101207_can_t_create_sj_ADXT_StartMemIdx D_0021D310
#endif
#include "cri/adxstm_ob.h" /* Outbreak's layout */
#include "cri/adxsjd_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"
#include "cri/adxrna.h"
#include "cri/adxcrs.h"
#include "cri/cri_adxf.h"

/* a big-endian word of an ACX file */
#define ACX_WORD(x) \
    ((int)((((unsigned int)(x) >> 24) | ((x) << 24)) | ((((x) << 8) & 0xFF0000) | (((x) >> 8) & 0xFF00))))

extern char E02080810_ADXT_StartMemIdx_parameter_error[];
extern char E8101207_can_t_create_sj_ADXT_StartMemIdx[];
extern char E02080860_ADXT_SetKeyString_parameter_error[];
extern char D_0021CB28[]; /* "E02080804 ADXT_Create: parameter error" */
extern int adxt_def_svrfreq;

void adxt_detach_ac3(AdxtObj *adxt);
void ADX_SetDecodeSteAsMonoSw(int sw);

#ifndef VERSION_F2
int adxt_def_svrfreq = 0;
#endif

char D_0021CB28[40] = "E02080804 ADXT_Create: parameter error";

char E02080805_ADXT_Destroy_parameter_error[40] = "E02080805 ADXT_Destroy: parameter error";

char E02080840_ADXT_SetSvrFreq_parameter_error[48] = "E02080840 ADXT_SetSvrFreq: parameter error";

#ifndef VERSION_F2
char E02080860_ADXT_SetKeyString_parameter_error[48] = "E02080860 ADXT_SetKeyString: parameter error";
#endif

char E02080811_ADXT_StartAfs_parameter_error[48] = "E02080811 ADXT_StartAfs: parameter error";

char E8101202_ADXT_StartAfs_can_t_open[40] = "E8101202 ADXT_StartAfs: can't open ";

char E02080807_ADXT_StartFname_parameter_error[48] = "E02080807 ADXT_StartFname: parameter error";

char E02080809_ADXT_StartMem2_parameter_error[48] = "E02080809 ADXT_StartMem2: parameter error";

char E8101207_can_t_create_sj_ADXT_StartMem[48] = "E8101207: can't create sj (ADXT_StartMem)\n";

#ifndef VERSION_F2
char E02080810_ADXT_StartMemIdx_parameter_error[48] = "E02080810 ADXT_StartMemIdx: parameter error";

char E8101207_can_t_create_sj_ADXT_StartMemIdx[48] = "E8101207: can't create sj (ADXT_StartMemIdx)";
#endif

#ifdef VERSION_F2
int adxt_def_svrfreq = 0;
#endif

/* Stops a player and frees it with everything it made: output, decoder, stream, file list and joints. */
// src: DW4 src/cri/adxt.c ADXT_Destroy
void ADXT_Destroy(AdxtObj *adxt) {
    AdxStmObj *stm;
    int i;

    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080805_ADXT_Destroy_parameter_error);
        return;
    }
    adxt_detach_ac3(adxt);
    ADXT_DetachPl2(adxt);
    if (adxt->used == 1) {
        ADXT_Stop(adxt);
    }
    if (adxt->rna != 0) {
        Ps2Rna *rna = adxt->rna;
        adxt->rna = 0;
        ADXRNA_Destroy(rna);
    }
    if (adxt->sjd != 0) {
        AdxSjdObj *sjd = adxt->sjd;
        adxt->sjd = 0;
        ADXSJD_Destroy(sjd);
    }
    if ((stm = adxt->stm) != 0) {
        adxt->stm = 0;
        ADXSTM_EntryEosFunc(stm, 0, 0);
        ADXSTM_Destroy(stm);
    }
    if (adxt->lsc != 0) {
        LscObj *lsc = adxt->lsc;
        adxt->lsc = 0;
        LSC_Destroy(lsc);
    }
    ADXCRS_Lock();
    if (adxt->sjf != 0) {
        SfdSj *sj = adxt->sjf;
        adxt->sjf = 0;
        sj->vtbl->destroy(sj);
    }
    for (i = 0; i < adxt->maxnch; i++) {
        if (adxt->sjo[i] != 0) {
            SfdSj *sj = adxt->sjo[i];
            adxt->sjo[i] = 0;
            sj->vtbl->destroy(sj);
        }
        if (adxt->ampsji[i] != 0) {
            SfdSj *sj = adxt->ampsji[i];
            adxt->ampsji[i] = 0;
            sj->vtbl->destroy(sj);
        }
        if (adxt->ampsjo[i] != 0) {
            SfdSj *sj = adxt->ampsjo[i];
            adxt->ampsjo[i] = 0;
            sj->vtbl->destroy(sj);
        }
    }
    if (adxt->amp != 0) {
        AdxAmpObj *amp = adxt->amp;
        adxt->amp = 0;
        ADXAMP_Destroy(amp);
    }
    memset(adxt, 0, sizeof(AdxtObj));
    adxt->used = 0;
    ADXCRS_Unlock();
}

/* Sets how often a second the server is called. */
// src: DW4 src/cri/adxt.c ADXT_SetSvrFreq
void ADXT_SetSvrFreq(AdxtObj *adxt, int freq) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080840_ADXT_SetSvrFreq_parameter_error);
        return;
    }
    adxt->svrfreq = freq;
}

/* Switches to mono output: two channels are decoded as one. */
void ADXT_SetOutputMono(int flag) {
    ADX_SetDecodeSteAsMonoSw(flag);
}

/* Sets the key text of the handle's stream. */
void ADXT_SetKeyString(AdxtObj *adxt, char *str) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080860_ADXT_SetKeyString_parameter_error);
        return;
    }
    ADXSJD_SetExtString(adxt->sjd, str);
}

/* Stops the player and plays file flid of archive ptid; the stream itself starts once the old one has stopped. */
// src: DW4 src/cri/adxt.c ADXT_StartAfs
void ADXT_StartAfs(AdxtObj *adxt, int ptid, int flid) {
    char idstr[16];
    void *dir;
    int ofst;
    int nsct;

    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080811_ADXT_StartAfs_parameter_error);
        return;
    }
    ADXT_Stop(adxt);
    if (ADXF_GetFnameRangeEx(ptid, flid, adxt->fnbuf, &dir, &ofst, &nsct) != 0) {
        return;
    }
    if (adxt->stm == 0) {
        ADXERR_ItoA2(ptid, flid, idstr, 16);
        ADXERR_CallErrFunc2(E8101202_ADXT_StartAfs_can_t_open, idstr);
        adxt->ercode = ADXT_ERR_SHRTBUF;
        adxt->stat = ADXT_STAT_ERROR;
    } else {
        adxt->fname = adxt->fnbuf;
        adxt->dir = dir;
        adxt->ofst = ofst;
        adxt->nsct = nsct;
        adxt->stat = ADXT_STAT_DECINFO;
        adxt->stm_req = 1;
        adxt->pmode = ADXT_PMODE_AFS;
        adxt->lnkflg = 0;
    }
}

/* Stops the player and plays file fname; the stream itself starts once the old one has stopped. */
void ADXT_StartFname(AdxtObj *adxt, char *fname) {
    if (adxt == 0 || fname == 0) {
        ADXERR_CallErrFunc1(E02080807_ADXT_StartFname_parameter_error);
        return;
    }
    ADXT_Stop(adxt);
    strcpy(adxt->fnbuf, fname);
    adxt->fname = adxt->fnbuf;
    adxt->dir = 0;
    adxt->ofst = 0;
    adxt->nsct = 0xFFFFF;
    adxt->stat = ADXT_STAT_DECINFO;
    adxt->stm_req = 1;
    adxt->pmode = ADXT_PMODE_FNAME;
    adxt->lnkflg = 0;
}

/* Plays a sound in memory whose length is not known. */
void ADXT_StartMem(AdxtObj *adxt, char *data) {
    ADXT_StartMem2(adxt, data, 0x40000000);
}

/* Plays a sound of size bytes in memory. */
// src: DW4 src/cri/adxt.c ADXT_StartMem2
void ADXT_StartMem2(AdxtObj *adxt, char *data, int size) {
    SfdSj *sj;

    if (adxt == 0 || data == 0 || size < 0) {
        ADXERR_CallErrFunc1(E02080809_ADXT_StartMem2_parameter_error);
        return;
    }
    ADXT_Stop(adxt);
    ADXCRS_Lock();
    sj = SJMEM_Create(data, size);
    if (sj == 0) {
        ADXCRS_Unlock();
        ADXERR_CallErrFunc1(E8101207_can_t_create_sj_ADXT_StartMem);
        return;
    }
    adxt_start_sj(adxt, sj);
    adxt->pmode = ADXT_PMODE_MEM;
    adxt->lnkflg = 0;
    ADXCRS_Unlock();
}

/* Plays stream no of an ACX file in memory. */
void ADXT_StartMemIdx(AdxtObj *adxt, AcxHeader *acx, int no) {
    SfdSj *sj;

    if (adxt == 0 || acx == 0 || no < 0) {
        ADXERR_CallErrFunc1(E02080810_ADXT_StartMemIdx_parameter_error);
        return;
    }
    ADXT_Stop(adxt);
    if (no >= ACX_WORD(acx->count) || no < 0) {
        return;
    }
    ADXCRS_Lock();
    /* match: acx->ent[no].ofst takes other registers. */
    sj = SJMEM_Create((char *)acx + ACX_WORD((acx->ent + no)->ofst), 0x40000000);
    if (sj == 0) {
        ADXCRS_Unlock();
        ADXERR_CallErrFunc1(E8101207_can_t_create_sj_ADXT_StartMemIdx);
        return;
    }
    adxt_start_sj(adxt, sj);
    adxt->pmode = ADXT_PMODE_MEM;
    adxt->lnkflg = 0;
    ADXCRS_Unlock();
}

/* A handle in the first free adxt_obj slot, with its ring buffers carved from work (64-byte aligned): the output
   buffers (0x40C0 bytes per channel), the input buffer, and the file name buffer after it.
   Returns 0 when no slot is free or a part cannot be made; only bad arguments are reported. */
// src: DW4 src/cri/adxt.c ADXT_Create
AdxtObj *ADXT_Create(int maxnch, char *work, int worksize) {
    AdxtObj *adxt;
    char *buf;
    int rest;
    int i;
    int id;

    buf = (char *)(((int)work + 63) & ~63);
    rest = worksize - (buf - work);
    if (maxnch < 0 || work == 0 || worksize < 0) {
        ADXERR_CallErrFunc1(D_0021CB28);
        return 0;
    }
    for (id = 0; id < ADXT_MAX_OBJ; id++) {
        if (adxt_obj[id].used == 0) {
            break;
        }
    }
    if (id == ADXT_MAX_OBJ) {
        return 0;
    }
    adxt = &adxt_obj[id];
    memset(adxt, 0, sizeof(AdxtObj));
    adxt->maxnch = maxnch;
    adxt->ibuf = buf + maxnch * 0x40C0;
    adxt->obuf = buf;
    adxt->obufsize = 0x2000;
    adxt->obufdist = 0x2060;
    adxt->ibufbsize = (rest - maxnch * 0x40C0 - 0x124) / 2048 * 2048;
    adxt->ibufxsize = 0x24;
    adxt->fnbuf = adxt->ibuf + (adxt->ibufbsize + adxt->ibufxsize);
    adxt->sji = 0;
    adxt->sjf = SJRBF_Create(adxt->ibuf, adxt->ibufbsize, adxt->ibufxsize);
    if (adxt->sjf == 0) {
        goto fail;
    }
    adxt->stm = ADXSTM_Create(adxt->sjf, 0);
    if (adxt->stm == 0) {
        goto fail;
    }
    for (i = 0; i < maxnch; i++) {
        adxt->sjo[i] = SJRBF_Create(adxt->obuf + adxt->obufdist * i * 2, adxt->obufsize * 2,
                                    (adxt->obufdist - adxt->obufsize) * 2);
        if (adxt->sjo[i] == 0) {
            goto fail;
        }
    }
    adxt->sjd = ADXSJD_Create(adxt->sjf, maxnch, adxt->sjo);
    if (adxt->sjd == 0) {
        goto fail;
    }
    adxt->rna = ADXRNA_Create(adxt->sjo, maxnch);
    if (adxt->rna == 0) {
        goto fail;
    }
    adxt->lsc = LSC_Create(adxt->sjf);
    if (adxt->lsc == 0) {
fail: /* match: with this part at the end of the function the code differs */
        ADXT_Destroy(adxt);
        return 0;
    }
    LSC_SetStmHndl(adxt->lsc, adxt->stm);
    adxt->svrfreq = adxt_def_svrfreq;
    adxt->outvol = 0;
    adxt->maxsct = adxt->ibufbsize / ADXT_SCT_LEN;
    adxt->minsct = (float)adxt->maxsct * 0.85f;
    for (i = 0; i < maxnch; i++) {
        adxt->outpan[i] = -128;
    }
    adxt->outbalance = 0;
    adxt->lpflg = 1;
    adxt->trp = 0;
    adxt->wpos = 0;
    adxt->mofst = 0;
    adxt->ercode = 0;
    adxt->edecpos = 0;
    adxt->edeccnt = 0;
    adxt->eshrtcnt = 0;
    adxt->autorcvr = 1;
    adxt->pause_flag = 0;
    adxt->time_ofst = 0;
    adxt->lnkflg = 0;
    adxt->used = 1;
    return adxt;
}

// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > convjobs.c */
/* CRI ADXPD: the jobs that decode blocks of ADX samples.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/convjobs.c. */
#include "cri/adxpd.h"
#include "cri/string_2.h"
#include "cri/adxdcd.h"

AdxPdObj adxpd_obj[ADXPD_MAX_OBJ] = {0};

int adxpd_odd_block_error __attribute__((aligned(8))) = 0;

/* Clears all decode jobs. */
// src: DW4 src/cri/convjobs.c ADXPD_Init
void ADXPD_Init(void) {
    memset(adxpd_obj, 0, sizeof(adxpd_obj));
}

/* Clears all decode jobs. */
// src: DW4 src/cri/convjobs.c ADXPD_Finish
void ADXPD_Finish(void) {
    memset(adxpd_obj, 0, sizeof(adxpd_obj));
}

/* Takes a free job, set up for 44100 Hz with a 500 Hz cutoff; 0 when all are taken. */
// src: DW4 src/cri/convjobs.c ADXPD_Create
AdxPdObj *ADXPD_Create(void) {
    AdxPdObj *pd;
    int i;
    for (i = 0; i < ADXPD_MAX_OBJ; i++) {
        if (adxpd_obj[i].used == 0) {
            break;
        }
    }
    if (i == ADXPD_MAX_OBJ) {
        return 0;
    }
    pd = &adxpd_obj[i];
    memset(pd, 0, sizeof(AdxPdObj));
    pd->used = 1;
    pd->id = i;
    pd->mode = 0;
    pd->stat = ADXPD_STAT_STOP;
    ADX_GetCoefficient(500, 44100, &pd->k0, &pd->k1);
    memset(pd->dly, 0, sizeof(pd->dly));
    return pd;
}

/* Sets the prediction coefficients for a sampling rate and cutoff frequency. */
// src: DW4 src/cri/convjobs.c ADXPD_SetCoef
void ADXPD_SetCoef(AdxPdObj *pd, int sfreq, int cutoff) {
    ADX_GetCoefficient(cutoff, sfreq, &pd->k0, &pd->k1);
}

/* Sets the two past samples of both channels. */
// src: DW4 src/cri/convjobs.c ADXPD_SetDly
void ADXPD_SetDly(AdxPdObj *pd, unsigned short *dly1, unsigned short *dly2) {
    pd->dly[0][0] = dly1[0];
    pd->dly[0][1] = dly2[0];
    pd->dly[1][0] = dly1[1];
    pd->dly[1][1] = dly2[1];
}

/* Gives the two past samples of both channels. */
// src: DW4 src/cri/convjobs.c ADXPD_GetDly
void ADXPD_GetDly(AdxPdObj *pd, unsigned short *dly1, unsigned short *dly2) {
    dly1[0] = pd->dly[0][0];
    dly2[0] = pd->dly[0][1];
    dly1[1] = pd->dly[1][0];
    dly2[1] = pd->dly[1][1];
}

/* Sets the key of encrypted ADX data. */
// src: DW4 src/cri/convjobs.c ADXPD_SetExtPrm
void ADXPD_SetExtPrm(AdxPdObj *pd, short seed, short mul, short add) {
    pd->seed = seed;
    pd->mul = mul;
    pd->add = add;
}

/* Gives the key of encrypted ADX data, as far as decoding has moved it on. */
// src: DW4 src/cri/convjobs.c ADXPD_GetExtPrm
void ADXPD_GetExtPrm(AdxPdObj *pd, unsigned short *seed, unsigned short *mul, unsigned short *add) {
    *seed = pd->seed;
    *mul = pd->mul;
    *add = pd->add;
}

/* Gives a job back. */
// src: DW4 src/cri/convjobs.c ADXPD_Destroy
void ADXPD_Destroy(AdxPdObj *pd) {
    if (pd != 0) {
        pd->used = 0;
        memset(pd, 0, sizeof(AdxPdObj));
    }
}

/* Sets the job's mode. */
// src: DW4 src/cri/convjobs.c ADXPD_SetMode
void ADXPD_SetMode(AdxPdObj *pd, int mode) {
    pd->mode = mode;
}

/* The job's state (ADXPD_STAT_*). */
// src: DW4 src/cri/convjobs.c ADXPD_GetStat
int ADXPD_GetStat(AdxPdObj *pd) {
    return pd->stat;
}

/* Gives a stopped job nblk blocks of stereo data to decode; 1 when it was taken. */
// src: DW4 src/cri/convjobs.c ADXPD_EntrySte
int ADXPD_EntrySte(AdxPdObj *pd, unsigned char *ibuf, int nblk, short *obufl, short *obufr) {
    if (pd->stat == ADXPD_STAT_STOP) {
        pd->obufr = obufr;
        pd->ibuf = ibuf;
        pd->nblk = nblk;
        pd->obufl = obufl;
        pd->channels = ADXPD_CH_STEREO;
        return 1;
    }
    return 0;
}

/* Queues a stopped job. */
// src: DW4 src/cri/convjobs.c ADXPD_Start
void ADXPD_Start(AdxPdObj *pd) {
    if (pd->stat == ADXPD_STAT_STOP) {
        pd->nblk_decoded = 0;
        pd->stat = ADXPD_STAT_DECODE_QUEUED;
    }
}

/* Stops a job and clears its past samples. */
// src: DW4 src/cri/convjobs.c ADXPD_Stop
void ADXPD_Stop(AdxPdObj *pd) {
    pd->stat = ADXPD_STAT_STOP;
    memset(pd->dly, 0, sizeof(pd->dly));
}

/* Makes a finished job ready for new data. */
// src: DW4 src/cri/convjobs.c ADXPD_Reset
void ADXPD_Reset(AdxPdObj *pd) {
    if (pd->stat == ADXPD_STAT_DECEND) {
        pd->stat = ADXPD_STAT_STOP;
    }
}

/* How many blocks the job has decoded. */
// src: DW4 src/cri/convjobs.c ADXPD_GetNumBlk
int ADXPD_GetNumBlk(AdxPdObj *pd) {
    return pd->nblk_decoded;
}

/* Notes that a stereo job decoded an odd number of blocks. */
// src: DW4 src/cri/convjobs.c adxpd_error
void adxpd_error(void) {
    adxpd_odd_block_error = 1;
}

/* Decodes a queued job's blocks in one go. */
// src: DW4 src/cri/convjobs.c ADXPD_ExecHndl
void ADXPD_ExecHndl(AdxPdObj *pd) {
    if (pd->stat == ADXPD_STAT_DECODE_QUEUED) {
        pd->stat = ADXPD_STAT_DECODING;
    }
    if (pd->stat != ADXPD_STAT_DECODING) {
        return;
    }
    if (pd->channels == ADXPD_CH_MONO) {
        pd->nblk_decoded = ADX_DecodeMono4(pd->ibuf, pd->nblk, pd->obufl, pd->dly[0], pd->k0,
                                           pd->k1, &pd->seed, pd->mul, pd->add);
    } else {
        pd->nblk_decoded = ADX_DecodeSte4(pd->ibuf, pd->nblk, pd->obufl, pd->dly[0], pd->obufr,
                                          pd->dly[1], pd->k0, pd->k1, &pd->seed, pd->mul, pd->add);
        if (pd->nblk_decoded % 2 == 1) {
            adxpd_error();
        }
    }
    pd->stat = ADXPD_STAT_DECEND;
}

/* Runs every job in use. */
// src: DW4 src/cri/convjobs.c ADXPD_ExecServer
void ADXPD_ExecServer(void) {
    int i;
    for (i = 0; i < ADXPD_MAX_OBJ; i++) {
        if (adxpd_obj[i].used == 1) {
            ADXPD_ExecHndl(&adxpd_obj[i]);
        }
    }
}

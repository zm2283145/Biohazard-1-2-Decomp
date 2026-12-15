// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxamp.c */
/* CRI ADXAMP: the peak level of each channel of decoded sound, one record per frame.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxamp.c. */
#include "cri/adxamp.h"
#include "cri/adxcrs.h"
#include "cri/string_2.h"

#define ADXAMP_MAX_OBJ 16
#define ADXAMP_MAX_CH 2

enum AdxAmpStat {
    ADXAMP_STAT_STOP = 0,
    ADXAMP_STAT_EXEC = 2
};

struct AdxAmpObj {
    signed char used;               /* 0x00 */
    signed char stat;               /* 0x01: ADXAMP_STAT_* */
    signed char maxnch;             /* 0x02 */
    char rsrv;                      /* 0x03 */
    SfdSj *sji[ADXAMP_MAX_CH];      /* 0x04: decoded samples in */
    SfdSj *sjo[ADXAMP_MAX_CH];      /* 0x0c: amplitude records out */
    int nsmpl[ADXAMP_MAX_CH];       /* 0x14: samples measured, per channel */
    int nch;                        /* 0x1c */
    int sfreq;                      /* 0x20 */
    float frmlen;                   /* 0x24: seconds per measured frame */
    float frmprd;                   /* 0x28 */
    int nfrm;                       /* 0x2c: frames measured */
};

extern int adxamp_init_cnt;
extern AdxAmpObj adxamp_obj[ADXAMP_MAX_OBJ];

void adxamp_extract(AdxAmpObj *amp);

/* Clears the handles when the first user starts the library. */
// src: DW4 src/cri/adxamp.c ADXAMP_Init
void ADXAMP_Init(void) {
    if (adxamp_init_cnt == 0) {
        memset(adxamp_obj, 0, sizeof(adxamp_obj));
    }
    adxamp_init_cnt++;
}

/* Clears the handles when the last user ends the library. */
// src: DW4 src/cri/adxamp.c ADXAMP_Finish
void ADXAMP_Finish(void) {
    if (--adxamp_init_cnt == 0) {
        memset(adxamp_obj, 0, sizeof(adxamp_obj));
    }
}

/* Takes a free handle for maxnch channels: samples come from sji, records go to sjo. 0 when all 16 are taken. */
// src: DW4 src/cri/adxamp.c ADXAMP_Create
AdxAmpObj *ADXAMP_Create(int maxnch, SfdSj **sji, SfdSj **sjo) {
    AdxAmpObj *amp;
    int i;
    int ch;

    for (i = 0; i < ADXAMP_MAX_OBJ; i++) {
        if (adxamp_obj[i].used == 0) {
            break;
        }
    }
    if (i == ADXAMP_MAX_OBJ) {
        return 0;
    }
    ADXCRS_Lock();
    amp = &adxamp_obj[i];
    amp->maxnch = maxnch;
    for (ch = 0; ch < maxnch; ch++) {
        amp->nsmpl[ch] = 0;
        amp->sji[ch] = sji[ch];
        amp->sjo[ch] = sjo[ch];
    }
    amp->sfreq = 44100;
    amp->stat = ADXAMP_STAT_STOP;
    amp->nfrm = 0;
    amp->frmlen = 0.1f;
    amp->nch = maxnch;
    amp->frmprd = 0.1f;
    amp->used = 1;
    ADXCRS_Unlock();
    return amp;
}

/* Gives a handle back. */
// src: DW4 src/cri/adxamp.c ADXAMP_Destroy
void ADXAMP_Destroy(AdxAmpObj *amp) {
    if (amp != 0) {
        ADXCRS_Lock();
        memset(amp, 0, sizeof(AdxAmpObj));
        ADXCRS_Unlock();
    }
}

/* The handle's state (ADXAMP_STAT_*). */
// src: DW4 src/cri/adxamp.c ADXAMP_GetStat
int ADXAMP_GetStat(AdxAmpObj *amp) {
    return amp->stat;
}

/* Empties every input and output stream joint and starts measuring. */
// src: DW4 src/cri/adxamp.c ADXAMP_Start
void ADXAMP_Start(AdxAmpObj *amp) {
    SfdSjChunk ck;
    SfdSj *sj;
    int ch;

    for (ch = 0; ch < amp->maxnch; ch++) {
        amp->nsmpl[ch] = 0;
    }
    amp->nfrm = 0;
    for (ch = 0; ch < amp->maxnch; ch++) {
        sj = amp->sji[ch];
        sj->vtbl->reset(sj);
        sj->vtbl->getChunk(sj, 0, sj->vtbl->getNumData(sj, 0), &ck);
        memset(ck.data, 0, ck.len);
        sj->vtbl->ungetChunk(sj, 0, &ck);
    }
    for (ch = 0; ch < amp->maxnch; ch++) {
        sj = amp->sjo[ch];
        sj->vtbl->reset(sj);
        sj->vtbl->getChunk(sj, 0, sj->vtbl->getNumData(sj, 0), &ck);
        memset(ck.data, 0, ck.len);
        sj->vtbl->ungetChunk(sj, 0, &ck);
    }
    amp->stat = ADXAMP_STAT_EXEC;
}

/* Stops measuring. */
// src: DW4 src/cri/adxamp.c ADXAMP_Stop
void ADXAMP_Stop(AdxAmpObj *amp) {
    amp->stat = ADXAMP_STAT_STOP;
}

/* One server step of a handle. */
// src: DW4 src/cri/adxamp.c ADXAMP_ExecHndl
void ADXAMP_ExecHndl(AdxAmpObj *amp) {
    if (amp->stat == ADXAMP_STAT_EXEC) {
        adxamp_extract(amp);
    }
}

/* One server step of every handle in use. */
// src: DW4 src/cri/adxamp.c ADXAMP_ExecServer
void ADXAMP_ExecServer(void) {
    AdxAmpObj *amp;
    int i;

    for (i = 0, amp = adxamp_obj; i < ADXAMP_MAX_OBJ; i++, amp++) {
        if (amp->used == 1) {
            ADXAMP_ExecHndl(amp);
        }
    }
}

/* How many samples of the first channel have been measured. */
// src: DW4 src/cri/adxamp.c ADXAMP_GetExtractNumSmpl
int ADXAMP_GetExtractNumSmpl(AdxAmpObj *amp) {
    return amp->nsmpl[0];
}

/* Sets the sampling rate the frame length is counted in. */
// src: DW4 src/cri/adxamp.c ADXAMP_SetSfreq
void ADXAMP_SetSfreq(AdxAmpObj *amp, int sfreq) {
    amp->sfreq = sfreq;
}

/* The sampling rate the frame length is counted in. */
// src: DW4 src/cri/adxamp.c ADXAMP_GetSfreq
int ADXAMP_GetSfreq(AdxAmpObj *amp) {
    return amp->sfreq;
}

/* Sets the length of a measured frame in seconds. */
// src: DW4 src/cri/adxamp.c ADXAMP_SetFrmLen
void ADXAMP_SetFrmLen(AdxAmpObj *amp, float frmlen) {
    amp->frmlen = frmlen;
}

/* One frame of every channel at a time: the peak of the absolute sample values, written with the running sample
   count, the sample rate and the frame length as a 16-byte record. Stops for good when a record has no room. */
// src: DW4 src/cri/adxamp.c adxamp_extract
void adxamp_extract(AdxAmpObj *amp) {
    SfdSjChunk ck;
    SfdSjChunk rec;
    short *sample;
    int *out;
    int ch;
    int frm;
    int navail;
    int nroom;
    int n;
    int got;
    int count;
    int peak;
    int value;
    int i;
    int k;

    frm = (int)(amp->sfreq * amp->frmlen);
    for (ch = 0; ch < amp->nch; ch++) {
        navail = amp->sji[ch]->vtbl->getNumData(amp->sji[ch], 1) / 2 / frm;
        nroom = amp->sjo[ch]->vtbl->getNumData(amp->sjo[ch], 0) / 16;
        n = navail < nroom ? navail : nroom;
        for (i = 0; i < n; i++) {
            peak = 0;
            for (got = 0; got < frm; got += count) {
                amp->sji[ch]->vtbl->getChunk(amp->sji[ch], 1, (frm - got) * 2, &ck);
                count = ck.len / 2;
                for (sample = (short *)ck.data, k = 0; k < count; k++, sample++) {
                    value = *sample;
                    if (value < 0) {
                        value = -value;
                    }
                    if (peak < value) {
                        peak = value;
                    }
                }
                amp->sji[ch]->vtbl->putChunk(amp->sji[ch], 0, &ck);
            }
            amp->sjo[ch]->vtbl->getChunk(amp->sjo[ch], 0, 16, &rec);
            if (rec.len == 0) {
                for (;;) {
                }
            }
            out = (int *)rec.data;
            out[0] = peak;
            out[1] = amp->nsmpl[ch];
            out[2] = amp->sfreq;
            out[3] = frm;
            amp->sjo[ch]->vtbl->putChunk(amp->sjo[ch], 1, &rec);
            amp->nsmpl[ch] += frm;
            amp->nfrm++;
        }
    }
}

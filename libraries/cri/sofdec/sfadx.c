// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > sfadx.c */
/* CRI Sofdec audio element (ADX): headers, buffer settings, the ADXT handle, the clock, pan and volume.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfadx.c. */
/* likely: SFADXT_SetOutPan, _GetOutPan, _SetOutVol, _GetOutVol and sfadxt_InsertSilence (high; DW4's code) */
#define SFADXT_SetOutPan MWSFD_set_child_ADXT_output_pan_adapter_candidate
#define SFADXT_GetOutPan MWSFD_get_child_ADXT_output_pan_adapter_candidate
#define SFADXT_SetOutVol MWSFD_set_child_ADXT_output_volume_adapter_candidate
#define SFADXT_GetOutVol MWSFD_get_child_ADXT_output_volume_adapter_candidate
#define sfadxt_InsertSilence Sofdec_audio_insert_zero_encoded_blocks_through_ADXT_child_candidate
#include "cri/string_2.h"
#include "cri/mps_ob.h" /* Outbreak's layout */
#include "cri/uty.h"
#include "cri/cri_adxt.h"
#include "cri/sfdply_ob.h" /* Outbreak's layout */

extern int sfadxt_stat[];
extern SfdAdxCfg sfadxt_para;
extern AdxtObj *sfadxt_save_hn;
extern char D_00222278[];

int sfadxt_ExecServerSub(SfdPly *h);
AdxtObj *sfadxt_RestoreAdxtHn(void);
int sfadxt_GetTime(void *sfd, int *time, int *unit);
void sfadxt_WaitStart(SfdPly *h, int value);
SfdRecAudio *sfadxt_GetHd(SfdPly *h);

/* Whether the data starts with an ADX header of the 288 bytes Sofdec uses, ended by the (c)CRI mark; the size goes to
   *headerSize. */
// src: DW4 src/cri/sfadx.c SFADXT_IsHeader
int SFADXT_IsHeader(unsigned char *header, int length, int *headerSize) {
    *headerSize = 288;
    if (length < 288) {
        return 0;
    }
    if (header[0] != 0x80) {
        return 0;
    }
    if (header[1] != 0) {
        return 0;
    }
    return strncmp(header + 282, D_00222278 /* "(c)CRI" */, 6) == 0;
}

/* Whether the data starts with the block that ends an ADX stream; its size goes to *headerSize. */
// src: DW4 src/cri/sfadx.c SFADXT_IsEndcode
int SFADXT_IsEndcode(unsigned char *header, int length, int *headerSize) {
    *headerSize = 18;
    if (length < 18) {
        return 0;
    }
    if (header[0] != 0x80) {
        return 0;
    }
    return header[1] == 1;
}

/* Sets the buffers the next movie's audio uses, both aligned to 32 bytes. */
// src: DW4 src/cri/sfadx.c SFD_SetAdxtPara
void SFD_SetAdxtPara(SfdAdxCfg *cfg) {
    sfadxt_para.bsize = cfg->bsize;
    sfadxt_para.buf = (char *)(((int)cfg->buf + 31) & ~31);
    sfadxt_para.xsize = cfg->xsize;
    sfadxt_para.maxnch = cfg->maxnch;
    sfadxt_para.work = (char *)(((int)cfg->work + 31) & ~31);
    sfadxt_para.rsv = cfg->rsv;
    sfadxt_para.worksize = cfg->worksize;
}

/* Audio element: starts ADXT and clears the buffer settings. */
// src: DW4 src/cri/sfadx.c SFADXT_Init
int SFADXT_Init(void) {
    ADXT_Init();
    SFA_Init();
    UTY_MemsetDword(&sfadxt_para, 0, sizeof(SfdAdxCfg) / 4);
    return 0;
}

/* Audio element: ends ADXT. */
// src: DW4 src/cri/sfadx.c SFADXT_Finish
int SFADXT_Finish(void) {
    SFA_Finish();
    ADXT_Finish();
    return 0;
}

/* Audio element: one server step. */
// src: DW4 src/cri/sfadx.c SFADXT_ExecServer
void SFADXT_ExecServer(SfdPly *h) {
    sfadxt_ExecServerSub(h);
}

/* Takes up to n bytes of free space from a stream joint. */
// src: DW4 src/cri/sfadx.c sfadxt_GetFreeChunk
void sfadxt_GetFreeChunk(SfdSj *sj, int n, SfdSjChunk *ck) {
    sj->vtbl->getChunk(sj, 0, n, ck);
}

/* Puts the len bytes written into a chunk as data and gives the rest of it back. */
// src: DW4 src/cri/sfadx.c sfadxt_PutDataChunk
void sfadxt_PutDataChunk(SfdSj *sj, int len, SfdSjChunk *ck) {
    SfdSjChunk rest;
    if (len == 0) {
        sj->vtbl->ungetChunk(sj, 0, ck);
        return;
    }
    SJ_SplitChunk(ck, len, ck, &rest);
    sj->vtbl->putChunk(sj, 1, ck);
    sj->vtbl->ungetChunk(sj, 0, &rest);
}

/* Counts the bytes of ADX blocks up to length, or up to the end block; *found says whether it was met. */
// src: DW4 src/cri/sfadx.c sfadxt_AdjDiscard
int sfadxt_AdjDiscard(char *records, int length, int *found) {
    int ftrlen;
    int pos;
    *found = 0;
    for (pos = 0; pos < length; pos += 18) {
        if (ADXT_IsEndcode(records, 18, &ftrlen) != 0) {
            *found = 1;
            break;
        }
        records += 18;
    }
    return pos;
}

/* Finds where the 18-byte ADX blocks start in data without a header. A start is right when no block from it begins with
   a set top bit; when none is, it takes the start that meets an end block furthest on, and reports an error without
   one. */
/* match: best is declared after found; in the plain order 8 instructions use other registers. */
// src: DW4 src/cri/sfadx.c sfadxt_SearchAlign
char *sfadxt_SearchAlign(SfdPly *h, char *buf, int size) {
    int ftrlen;
    char *end = buf + size;
    char *base;
    char *p;
    char *bestBase = 0;
    int found = 0;
    char *best = 0;
    for (base = buf; base < buf + 36; base += 2) {
        found = 0;
        for (p = base; p < end; p += 18) {
            if (*p < 0) {
                found = 1;
                if (ADXT_IsEndcode(p, 18, &ftrlen) != 0 && best < p) {
                    best = p;
                    bestBase = base;
                }
                break;
            }
        }
        if (!found) {
            break;
        }
    }
    if (found) {
        if (bestBase == 0) {
            sfd_ReportError(h, 0xFF000C0A);
            return buf;
        }
        base = bestBase;
    }
    return base;
}

/* The audio's channels and sampling rate from the seek record; -1 without one. */
// src: DW4 src/cri/sfadx.c sfadxt_GetNchSfreq
int sfadxt_GetNchSfreq(SfdPly *h, int *nch, int *sfreq) {
    SfdRecAudio *info = sfadxt_GetHd(h);
    if (info == 0) {
        return -1;
    }
    *nch = info->nch;
    *sfreq = info->sfreq;
    return 0;
}

/* Whether ADXT has read the audio's header. */
// src: DW4 src/cri/sfadx.c sfadxt_IsEndDecinfo
int sfadxt_IsEndDecinfo(AdxtObj *adxt) {
    if ((unsigned int)ADXT_GetStat(adxt) < 2) {
        return 0;
    }
    return 1;
}

/* Creates the ADXT handle, or on a reset takes the one that was kept; ADXT's own error recovery is off. */
// src: DW4 src/cri/sfadx.c sfadxt_CreateEx
AdxtObj *sfadxt_CreateEx(SfdAdxCfg *cfg) {
    AdxtObj *adxt;
    AdxtObj *ret;
    if (SFPLY_GetResetFlg() != 1) {
        adxt = ADXT_Create(cfg->maxnch, cfg->work, cfg->worksize);
    } else {
        adxt = sfadxt_RestoreAdxtHn();
    }
    ret = 0;
    if (adxt != 0) {
        ADXT_SetAutoRcvr(adxt, 0);
        ret = adxt;
    }
    return ret;
}

/* The ADXT handle kept over a reset. */
// src: DW4 src/cri/sfadx.c sfadxt_RestoreAdxtHn
AdxtObj *sfadxt_RestoreAdxtHn(void) {
    return sfadxt_save_hn;
}

/* Makes the audio the clock of the movie. */
// src: DW4 src/cri/sfadx.c sfadxt_SetTimeFn
void sfadxt_SetTimeFn(SfdPly *h) {
    SFTIM_SetTimeFn(h, sfadxt_GetTime, 2);
    SFSET_SetCond(h, SFD_COND_SYNCMODE, 2);
}

/* The audio's time, steadied with the CPU's timer. */
// src: DW4 src/cri/sfadx.c sfadxt_GetTimeTst
void sfadxt_GetTimeTst(void *blk, AdxtObj *adxt, int *out0, int *out1) {
    SfdRatio master;
    SfdRatio timer;
    SfdRatio result;
    int time;
    int unit;
    sfadxt_stat[0] = ADXT_GetStat(adxt);
    ADXT_GetTime(adxt, &time, &unit);
    master.num = time;
    master.den = unit;
    timer.num = UTY_GetTmr();
    timer.den = UTY_GetTmrUnit();
    SFTST_Calc(blk, &master, &timer, &result);
    *out0 = result.num;
    *out1 = result.den;
}

/* Frees an ADXT handle. */
// src: DW4 src/cri/sfadx.c sfadxt_DestroySub
int sfadxt_DestroySub(AdxtObj *adxt) {
    ADXT_Destroy(adxt);
    return 0;
}

/* Keeps an ADXT handle over a reset. */
// src: DW4 src/cri/sfadx.c sfadxt_SaveAdxtHn
int sfadxt_SaveAdxtHn(AdxtObj *adxt) {
    sfadxt_save_hn = adxt;
    return 0;
}

/* Audio element: nothing to do on standby. */
// src: DW4 src/cri/sfadx.c SFADXT_Standby
int SFADXT_Standby(void) {
    return 0;
}

/* Audio element: lets the sound go. */
// src: DW4 src/cri/sfadx.c SFADXT_Start
int SFADXT_Start(SfdPly *h) {
    sfadxt_WaitStart(h, 0);
    return 0;
}

/* Pauses the sound and its clock, or lets them go on. */
// src: DW4 src/cri/sfadx.c sfadxt_WtPause
void sfadxt_WtPause(AdxtObj *adxt, SfdTst *blk, int value) {
    ADXT_Pause(adxt, value);
    SFTST_Pause(blk, value);
}

/* How many samples one video frame lasts at a sampling rate. */
// src: DW4 src/cri/sfadx.c sfadxt_GetTimeOneFrmAudio
void sfadxt_GetTimeOneFrmAudio(void *blk, int *result, int target) {
    int x;
    int y;
    SFTIM_GetTimeOneFrmVideo(blk, &x, &y);
    *result = UTY_MulDiv(target, x, y);
}

/* Audio element: does not take this call; reports an error. */
// src: DW4 src/cri/sfadx.c SFADXT_GetWrite
void SFADXT_GetWrite(SfdPly *h) {
    sfd_ReportError(h, 0xFF000C03);
}

/* Audio element: does not take this call; reports an error. */
// src: DW4 src/cri/sfadx.c SFADXT_AddWrite
void SFADXT_AddWrite(SfdPly *h) {
    sfd_ReportError(h, 0xFF000C03);
}

/* Audio element: does not take this call; reports an error. */
// src: DW4 src/cri/sfadx.c SFADXT_GetRead
void SFADXT_GetRead(SfdPly *h) {
    sfd_ReportError(h, 0xFF000C03);
}

/* Audio element: does not take this call; reports an error. */
// src: DW4 src/cri/sfadx.c SFADXT_AddRead
void SFADXT_AddRead(SfdPly *h) {
    sfd_ReportError(h, 0xFF000C03);
}

/* Sets the left to right position of a channel of the movie's sound. */
void SFADXT_SetOutPan(SfdPly *h, int ch, int pan) {
    ADXT_SetOutPan(h->trn[3].hn.adxt->adxt, ch, pan);
}

/* The left to right position of a channel of the movie's sound. */
int SFADXT_GetOutPan(SfdPly *h, int ch) {
    return ADXT_GetOutPan(h->trn[3].hn.adxt->adxt, ch);
}

/* Sets the volume of the movie's sound. */
void SFADXT_SetOutVol(SfdPly *h, int vol) {
    ADXT_SetOutVol(h->trn[3].hn.adxt->adxt, vol);
}

/* The volume of the movie's sound. */
int SFADXT_GetOutVol(SfdPly *h) {
    return ADXT_GetOutVol(h->trn[3].hn.adxt->adxt);
}

/* Has the decoder play nsmpl silent samples first; returns how many it took. */
int sfadxt_InsertSilence(SfdPly *h, int nch, int nsmpl) {
    return ADXT_InsertSilence(h->trn[3].hn.adxt->adxt, nch, nsmpl);
}

int sfadxt_stat[2] = {
    0, 0,
};

// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > sfadx_scan.c */
/* CRI Sofdec audio element (ADX): the steps that bring the audio into ADXT, lined up with the video; time, pause and
   seek.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfadx.c. */
/* likely: SFTIM_GetAudioStartSample, _GetVideoStartSample, _SetStartTime and sfadxt_InsertSilence (high; DW4's code) */
#define SFTIM_GetAudioStartSample Sofdec_convert_cached_clock118_by_sample_rate_over22500_candidate
#define SFTIM_GetVideoStartSample Sofdec_choose_available_video_position_pair_and_convert_to_audio_rate_candidate
#define SFTIM_SetStartTime Sofdec_store_audio_synchronization_position_pair_candidate
#define sfadxt_InsertSilence Sofdec_audio_insert_zero_encoded_blocks_through_ADXT_child_candidate
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mcp.h"
#include "cri/string_2.h"
#include "libc/math_2.h"
#include "cri/cri_adxt.h"


void sfadxt_GetFreeChunk(SfdSj *sj, int n, SfdSjChunk *ck);
void sfadxt_PutDataChunk(SfdSj *sj, int len, SfdSjChunk *ck);
int sfadxt_IsPrepEnd(SfdPly *h);
int sfadxt_IsEndDecinfo(AdxtObj *adxt);
void sfadxt_GetTimeTst(void *blk, AdxtObj *adxt, int *out0, int *out1);
void sfadxt_DoPause(SfdPly *h, int value);
void sfadxt_WtPause(AdxtObj *adxt, SfdTst *blk, int value);
void sfadxt_GetTimeOneFrmAudio(void *blk, int *result, int target);
SfdRecAudio *sfadxt_GetHd(SfdPly *h);
int sfadxt_InsertSilence(SfdPly *h, int nch, int size);
int sfadxt_AdjDiscard(char *records, int length, int *found);
int sfadxt_GetNchSfreq(SfdPly *h, int *nch, int *rate);
char *sfadxt_SearchAlign(SfdPly *h, char *buf, int size);

char sfadxt_silence[32] =
    "\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "(c)CRI";

/* Audio element: sets the playback speed, in thousandths, as a change of pitch in semitones and cents. */
// src: DW4 src/cri/sfadx.c SFADXT_SetSpeed
void SFADXT_SetSpeed(SfdPly *h, int speed) {
    SfdTrnSlot *slot = &h->trn[3];
    float cents;
    int semitones;
    int rest;

    cents = ((float)log(speed) - 6.907755f) * 1731.23401f; /* 1200 / ln 2 times ln(speed / 1000) */
    semitones = cents * 0.01f;
    rest = (int)cents - semitones * 100;
    ADXT_SetTranspose(slot->hn.adxt->adxt, semitones, rest);
}

/* The last step: copies audio from the input buffer into the decoder's, at most 0x19000 bytes; *out is how many. */
// src: DW4 src/cri/sfadx.c sfadxt_CopyData
void sfadxt_CopyData(SfdPly *h, char *dst, int max, int *out) {
    SfdAdxCtx *ctx = h->trn[3].hn.adxt;
    SfdSj *sj = ctx->sj;
    SfdSjChunk ck;
    int n;
    sfadxt_GetFreeChunk(sj, ctx->cfg.bsize, &ck);
    n = ck.len;
    if (max < n) {
        n = max;
    }
    if (n > 0x19000) {
        n = 0x19000;
    }
    MEM_Copy(ck.data, dst, n);
    sfadxt_PutDataChunk(sj, n, &ck);
    ctx->total += n;
    *out = n;
}

/* The step that lines the audio up with the video's start: discards the audio that comes before it, or has the decoder
   play silence until it. */
// src: DW4 src/cri/sfadx.c sfadxt_AdjustSync
void sfadxt_AdjustSync(SfdPly *h, char *buf, int size, int *used) {
    SfdTim *ring = &h->tim;
    SfdAdxCtx *ctx;
    int nch;
    int rate;
    int atEnd;
    int found;
    int footer;
    int lo;
    int hi;
    int diff;
    int result;
    int total;
    int chunk;
    int back;
    int r;

    *used = 0;
    ctx = h->trn[3].hn.adxt;
    if (sfadxt_GetNchSfreq(h, &nch, &rate) != 0) {
        ctx->step = sfadxt_CopyData;
        return;
    }
    lo = SFTIM_GetAudioStartSample(ring, rate);
    if (lo < 0) {
        return;
    }
    if (SFSET_GetCond(h, SFD_COND_VIDEO) == 0) {
        SFTIM_SetStartTime(ring, lo, rate);
        ctx->step = sfadxt_CopyData;
        return;
    }
    hi = SFTIM_GetVideoStartSample(ring, rate, &atEnd);
    if (hi < 0) {
        return;
    }
    result = 0;
    SFTIM_SetStartTime(ring, hi, rate);
    diff = hi - lo - ctx->pos;
    if (diff >= 0) {
        total = (diff >> 5) * nch * 18;
        found = 0;
        if (total > 0) {
            chunk = size / (nch * 18) * nch * 18;
            chunk = chunk < total ? chunk : total;
            result = sfadxt_AdjDiscard(buf, chunk, &found);
            ctx->pos += result / (nch * 18) << 5;
            total -= chunk;
        }
        if (total <= 0 && atEnd != 0) {
            ctx->step = sfadxt_CopyData;
            found = ADXT_IsEndcode(buf, size, &footer);
        }
        if (found != 0) {
            SFSET_SetCond(h, SFD_COND_AUDIO, 0);
        }
    } else if (atEnd != 0) {
        back = -diff;
        back = back / 32 * 32;
        if (back > 0) {
            r = sfadxt_InsertSilence(h, nch, back);
            ctx->pos -= r;
            back -= r;
        }
        if (back <= 0) {
            ctx->step = sfadxt_CopyData;
        }
    }
    *used = result;
}

/* The step that skips the ADX header (or, in streams older than version 1.08, searches for the first block). */
// src: DW4 src/cri/sfadx.c sfadxt_ExcludeHdr
void sfadxt_ExcludeHdr(SfdPly *h, char *buf, int size, int *used) {
    SfdAdxCtx *ctx;
    int len;
    int n;

    *used = 0;
    ctx = h->trn[3].hn.adxt;
    if (size < 288) {
        return;
    }
    if (ADXT_IsHeader(buf, size, &len) != 0) {
        n = len;
    } else if (SFHDS_GetMuxVerNum(h) < 108) {
        n = sfadxt_SearchAlign(h, buf, size) - buf;
    } else {
        n = 0;
    }
    *used = n;
    ctx->step = sfadxt_AdjustSync;
}

/* The first step: in streams older than version 1.08, skips the leading silent blocks and counts their samples. */
// src: DW4 src/cri/sfadx.c sfadxt_ExcludeSilence
void sfadxt_ExcludeSilence(SfdPly *h, char *buf, int size, int *used) {
    SfdAdxCtx *ctx;
    int pos;
    int nch;
    int rate;

    *used = 0;
    ctx = h->trn[3].hn.adxt;
    if (SFHDS_GetMuxVerNum(h) >= 108) {
        ctx->step = sfadxt_ExcludeHdr;
        return;
    }
    for (pos = 0; pos < size - 18; pos += 18) {
        if (memcmp(buf, sfadxt_silence, 18) != 0) {
            ctx->step = sfadxt_ExcludeHdr;
            break;
        }
        buf += 18;
    }
    *used = pos;
    if (sfadxt_GetNchSfreq(h, &nch, &rate) == 0) {
        ctx->pos += pos / (nch * 18) * 32;
    }
}

/* Marks the output buffer as prepared once the input is and ADXT is playing. */
// src: DW4 src/cri/sfadx.c sfadxt_ChkPrepFlg
void sfadxt_ChkPrepFlg(SfdPly *h) {
    SfdTrnSlot *sub = &h->trn[3];
    int sidx2 = sub->bufOut[0];
    int sidx = sub->bufIn;
    if (SFBUF_GetPrepFlg(h, sidx2) != 1 && SFBUF_GetPrepFlg(h, sidx) == 1 && sfadxt_IsPrepEnd(h) != 0) {
        SFBUF_SetPrepFlg(h, sidx2, 1);
    }
}

/* Whether ADXT is playing; its sound is paused until the movie starts. */
// src: DW4 src/cri/sfadx.c sfadxt_IsPrepEnd
int sfadxt_IsPrepEnd(SfdPly *h) {
    return ADXT_GetStat(h->trn[3].hn.adxt->adxt) == 3;
}

/* The first piece of data in the input buffer. */
// src: DW4 src/cri/sfadx.c sfadxt_RingGetRead
int sfadxt_RingGetRead(SfdPly *h, char **addr, int *size) {
    SfdBufStat stat;
    int ret = SFBUF_RingGetRead(h, h->trn[3].bufIn, &stat);
    *addr = stat.ck0.data;
    *size = stat.ck0.len;
    return ret;
}

/* Moves the read position of the audio part's input buffer n bytes on. */
// src: DW4 src/cri/sfadx.c sfadxt_RingAddRead
int sfadxt_RingAddRead(SfdPly *h, int n) {
    int ret = SFBUF_RingAddRead(h, h->trn[3].bufIn, n);
    if (ret != 0) {
        return ret;
    }
    return 0;
}

/* Puts the audio's rate, length, channels and byte rate into the seek record, once ADXT has read the header. */
// src: DW4 src/cri/sfadx.c sfadxt_SetAdxtHd
void sfadxt_SetAdxtHd(SfdPly *h) {
    SfdRecAudio *info = sfadxt_GetHd(h);
    AdxtObj *adxt;
    int n;
    if (info != 0 && info->valid == 0) {
        adxt = h->trn[3].hn.adxt->adxt;
        if (sfadxt_IsEndDecinfo(adxt) != 0) {
            info->sfreq = ADXT_GetSfreq(adxt);
            info->nsmpl = ADXT_GetNumSmpl(adxt);
            info->nch = ADXT_GetNumChan(adxt);
            n = info->sfreq * info->nch * 9 / 16;
            info->unit = 1;
            info->valid = 1;
            info->time = n;
        }
    }
}

/* Tells ADXT how often the server runs (condition 27) when that has changed. */
// src: DW4 src/cri/sfadx.c sfadxt_SetSvrFreq
void sfadxt_SetSvrFreq(SfdPly *h) {
    SfdAdxCtx *ctx = h->trn[3].hn.adxt;
    AdxtObj *adxt = ctx->adxt;
    int value = SFSET_GetCond(h, 27);
    if (ctx->opt27 != value) {
        ctx->opt27 = value;
        ADXT_SetSvrFreq(adxt, value);
    }
}

/* The movie's time by its audio; it never goes back. */
// src: DW4 src/cri/sfadx.c sfadxt_GetTime
int sfadxt_GetTime(void *sfd, int *time, int *unit) {
    SfdPly *h = sfd;
    SfdAdxCtx *ctx = h->trn[3].hn.adxt;
    AdxtObj *adxt = ctx->adxt;
    SfdTst *blk = &h->tim.tst;
    int nowTime;
    int nowUnit;
    if (SFTIM_ChkRegularTime(h, time, unit) == 0) {
        return 0;
    }
    if (h->stat == 4) {
        sfadxt_GetTimeTst(blk, adxt, &nowTime, &nowUnit);
        if (ctx->time < nowTime) {
            /* match: the unit is read before the time is stored; in the plain order the two change places */
            int newUnit = nowUnit;
            ctx->time = nowTime;
            ctx->unit = newUnit;
        }
    }
    *time = ctx->time;
    *unit = ctx->unit;
    return 0;
}

/* Audio element: stops the sound. */
// src: DW4 src/cri/sfadx.c SFADXT_Stop
int SFADXT_Stop(SfdPly *h) {
    ADXT_Stop(h->trn[3].hn.adxt->adxt);
    return 0;
}

/* Audio element: lets the sound go on (0), pauses it (1) or, while paused, moves it one video frame on (2). */
/* match: the rest is stored last, through carry; stored at once, 4 instructions change places. */
// src: DW4 src/cri/sfadx.c SFADXT_Pause
int SFADXT_Pause(SfdPly *h, unsigned int mode) {
    SfdAdxCtx *ctx;
    AdxtObj *adxt;
    int size;
    int pos;
    int at;
    int carry;
    SfdRatio pair;
    ctx = h->trn[3].hn.adxt;
    adxt = ctx->adxt;
    switch (mode) {
    case 0:
        ctx->carry = 0;
        sfadxt_DoPause(h, 0);
        break;
    case 1:
        sfadxt_DoPause(h, 1);
        break;
    case 2:
        if (sfadxt_IsEndDecinfo(adxt) == 0) {
            break;
        }
        size = ADXT_GetSfreq(adxt);
        sfadxt_GetTimeOneFrmAudio(h, &pos, size);
        at = pos + ctx->carry;
        carry = at - ADXT_DiscardSmpl(adxt, at);
        pair.num = pos;
        pair.den = size;
        ctx->carry = carry;
        SFTST_GoNextFrame(&h->tim.tst, &pair);
        break;
    }
    return 0;
}

/* Holds the sound until the movie starts, or lets it go; a paused movie stays paused. */
// src: DW4 src/cri/sfadx.c sfadxt_WaitStart
void sfadxt_WaitStart(SfdPly *h, int value) {
    SfdAdxCtx *ctx = h->trn[3].hn.adxt;
    SfdTst *blk = &h->tim.tst;
    AdxtObj *adxt;
    ctx->pause = value;
    adxt = ctx->adxt;
    if (value != 0 || h->pause != 1) {
        sfadxt_WtPause(adxt, blk, value);
    }
}

/* Audio element: after a seek, gives ADXT a header made from the seek record, as the data will start without one. */
// src: DW4 src/cri/sfadx.c SFADXT_Seek
int SFADXT_Seek(SfdPly *h) {
    SfdRecAudio *info;
    SfdAdxCtx *ctx;
    AdxtObj *adxt;
    info = sfadxt_GetHd(h);
    if (info == 0) {
        return 0;
    }
    ctx = h->trn[3].hn.adxt;
    adxt = ctx->adxt;
    if (ctx->started != 0) {
        return 0;
    }
    if (info->valid == 0) {
        return 0;
    }
    ADXT_InsertHdrSfa(adxt, info->nch, info->sfreq, info->nsmpl);
    ADXT_SetTimeOfst(adxt, 0);
    ctx->started = 1;
    ctx->step = sfadxt_ExcludeSilence;
    return 0;
}

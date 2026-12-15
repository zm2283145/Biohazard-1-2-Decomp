// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxsjd.c */
/* CRI ADX stream decoder (ADXSJD): decoding from one stream joint into others, and what the handle knows.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxsjd.c. */
#include "cri/adxb_ob.h" /* Outbreak's layout */
#include "cri/adxsjd_ob.h" /* Outbreak's layout */
#include "cri/adxdcd.h"

void adxsjd_clear(AdxSjdObj *sjd);

/* Tells the AHX and AC-3 decoders that no more data comes. */
// src: DW4 src/cri/adxsjd.c ADXSJD_TermSupply
void ADXSJD_TermSupply(AdxSjdObj *sjd) {
    ADXB_AhxTermSupply(sjd->adxb);
    ADXB_Ac3TermSupply(sjd->adxb);
}

/* Starts a decoder: the next thing it reads is the header. */
// src: DW4 src/cri/adxsjd.c ADXSJD_Start
void ADXSJD_Start(AdxSjdObj *sjd) {
    adxsjd_clear(sjd);
    sjd->stat = ADXSJD_STAT_DECHDR;
}

/* Stops a decoder. */
// src: DW4 src/cri/adxsjd.c ADXSJD_Stop
void ADXSJD_Stop(AdxSjdObj *sjd) {
    ADXB_Stop(sjd->adxb);
    sjd->stat = ADXSJD_STAT_STOP;
}

/* Where the block decoder writes next: takes a free chunk from every output and gives its place in the buffer, its
   room and how far the trap sample is, all in samples. */
// src: DW4 src/cri/adxsjd.c adxsjd_get_wr
short *adxsjd_get_wr(void *obj, int *offset, int *room, int *until_trap) {
    AdxSjdObj *sjd = obj;
    SfdSj *sjo = sjd->sjo[0];
    int ch;
    int n;

    for (ch = 0; ch < ADXB_GetNumChan(sjd->adxb); ch++) {
        sjd->sjo[ch]->vtbl->getChunk(sjd->sjo[ch], 0, 0x4000, &sjd->cko[ch]);
    }
    *offset = (sjd->cko[0].data - (char *)SJRBF_GetBufPtr(sjo)) / 2;
    n = sjd->cko[0].len / 2;
    *room = n < sjd->maxdecsmpl ? n : sjd->maxdecsmpl;
    if (sjd->dtrpsmpl >= 0) {
        *until_trap = sjd->dtrpsmpl - sjd->dtrpcnt;
    } else {
        *until_trap = 0x1fffffff;
    }
    return ADXB_GetPcmBuf(sjd->adxb);
}

/* Starts decoding the next piece of the stream: ends it at the footer or the last sample, waits while the output has
   no room for a block, and otherwise hands the input to the block decoder. */
// src: DW4 src/cri/adxsjd.c adxsjd_decexec_start
void adxsjd_decexec_start(AdxSjdObj *sjd) {
    AdxbObj *adxb;
    SfdSj *sji;
    SfdSjChunk rest;
    short ofst;
    int i;
    int len;
    int found;

    adxb = sjd->adxb;
    sji = sjd->sji;
    if (sjd->dtrpsmpl >= 0 && sjd->dtrpcnt >= sjd->dtrpsmpl && sjd->dtrpfunc != 0) {
        sjd->dtrpfunc(sjd->dtrpobj);
    }
    if (sjd->empty_end == 1 && sji->vtbl->getNumData(sji, 1) == 0) {
        sjd->stat = ADXSJD_STAT_DECEND;
        return;
    }
    sji->vtbl->getChunk(sji, 1, 0x7fffffff, &sjd->cki);
    if (ADXB_GetFormat(adxb) == ADXB_FORMAT_ADX && sjd->cki.len >= 4
        && (unsigned short)((*(unsigned short *)sjd->cki.data << 8) | ((unsigned char *)sjd->cki.data)[1]) == 0x8001) {
        sjd->stat = ADXSJD_STAT_DECEND;
        if (ADX_DecodeFooter(sjd->cki.data, sjd->cki.len, &ofst) == 0) {
            if (sjd->cki.len < ofst) {
                sji->vtbl->ungetChunk(sji, 1, &sjd->cki);
                return;
            }
            SJ_SplitChunk(&sjd->cki, ofst, &sjd->cki, &rest);
            sji->vtbl->putChunk(sji, 0, &sjd->cki);
            sji->vtbl->ungetChunk(sji, 1, &rest);
        }
        for (;;) {
            sji->vtbl->getChunk(sji, 1, 0x7fffffff, &sjd->cki);
            len = sjd->cki.len;
            if (len == 0) {
                break;
            }
            for (i = 0; i < sjd->cki.len; i++) {
                if (sjd->cki.data[i] != 0) {
                    break;
                }
            }
            found = i < len;
            SJ_SplitChunk(&sjd->cki, i, &sjd->cki, &rest);
            sji->vtbl->putChunk(sji, 0, &sjd->cki);
            sji->vtbl->ungetChunk(sji, 1, &rest);
            if (found) {
                break;
            }
        }
        return;
    }
    if (sjd->decpos >= ADXSJD_GetTotalNumSmpl(sjd)) {
        sjd->stat = ADXSJD_STAT_DECEND;
        sji->vtbl->ungetChunk(sji, 1, &sjd->cki);
        return;
    }
    if (ADXSJD_GetBlkSmpl(sjd) > sjd->sjo[0]->vtbl->getNumData(sjd->sjo[0], 0) / 2) {
        sji->vtbl->ungetChunk(sji, 1, &sjd->cki);
        return;
    }
    if (ADXB_GetFormat(adxb) == ADXB_FORMAT_AHX) {
        sji->vtbl->ungetChunk(sji, 1, &sjd->cki);
    }
    if (ADXB_GetFormat(adxb) == ADXB_FORMAT_AC3) {
        sji->vtbl->ungetChunk(sji, 1, &sjd->cki);
    }
    ADXB_EntryData(adxb, sjd->cki.data, sjd->cki.len);
    ADXB_Start(adxb);
}

/* Takes over what the block decoder has done: gives the used input back, shows the samples to the filter function,
   passes them to the outputs and counts them. */
// src: DW4 src/cri/adxsjd.c adxsjd_decexec_end
void adxsjd_decexec_end(AdxSjdObj *sjd) {
    AdxbObj *adxb;
    SfdSj *sji;
    SfdSjChunk ck;
    SfdSjChunk rest;
    int total;
    int bytes;
    int n;
    int ch;

    adxb = sjd->adxb;
    sji = sjd->sji;
    total = ADXB_GetTotalNumSmpl(adxb);
    bytes = ADXB_GetDecDtLen(adxb);
    n = ADXB_GetDecNumSmpl(adxb);
    total -= sjd->decpos;
    if (n >= total) {
        n = total;
    }
    SJ_SplitChunk(&sjd->cki, bytes, &ck, &rest);
    sji->vtbl->putChunk(sji, 0, &ck);
    sji->vtbl->ungetChunk(sji, 1, &rest);
    for (ch = 0; ch < ADXB_GetNumChan(sjd->adxb); ch++) {
        SJ_SplitChunk(&sjd->cko[ch], n * 2, &ck, &rest);
        if (sjd->dfltfunc != 0) {
            sjd->dfltfunc(sjd->dfltobj, ch, ck.data, ck.len);
        }
        sjd->sjo[ch]->vtbl->putChunk(sjd->sjo[ch], 1, &ck);
        sjd->sjo[ch]->vtbl->ungetChunk(sjd->sjo[ch], 0, &rest);
    }
    sjd->total_decsmpl += n;
    sjd->total_decdtlen += bytes;
    sjd->decpos += n;
    sjd->dtrpcnt += n;
    sjd->dtrpdtlen += bytes;
    ADXB_Reset(adxb);
}

/* Counts what a decoder that handles the streams itself (AHX, AC-3) has done. */
// src: DW4 src/cri/adxsjd.c adxsjd_decexec_extra
void adxsjd_decexec_extra(AdxSjdObj *sjd) {
    AdxbObj *adxb = sjd->adxb;
    int total = ADXB_GetTotalNumSmpl(adxb);
    int added = ADXB_GetDecDtLen(adxb);
    int step = ADXB_GetDecNumSmpl(adxb);
    int remaining = total - sjd->decpos;

    if (step < remaining) {
        remaining = step;
    }
    sjd->total_decsmpl += remaining;
    sjd->total_decdtlen += added;
    sjd->decpos += remaining;
}

/* How many bytes have been decoded. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetDecDtLen
int ADXSJD_GetDecDtLen(AdxSjdObj *sjd) {
    return sjd->total_decdtlen;
}

/* How many samples have been decoded. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetDecNumSmpl
int ADXSJD_GetDecNumSmpl(AdxSjdObj *sjd) {
    return sjd->total_decsmpl;
}

/* Sets the sample the decoder is at. */
// src: DW4 src/cri/adxsjd.c ADXSJD_SetDecPos
void ADXSJD_SetDecPos(AdxSjdObj *sjd, int value) {
    sjd->decpos = value;
}

/* The sample the decoder is at. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetDecPos
int ADXSJD_GetDecPos(AdxSjdObj *sjd) {
    return sjd->decpos;
}

/* Sets the key text of sounds without one of their own. */
// src: DW4 src/cri/adxsjd.c ADXSJD_SetDefExtString
void ADXSJD_SetDefExtString(const char *text) {
    ADXB_SetDefExtString(text);
}

/* Sets the decoder's key text. (DW4's ADXSJD_ResetDefFmt has the same code around another call.) */
// src: DW4 src/cri/adxsjd.c ADXSJD_ResetDefFmt
void ADXSJD_SetExtString(AdxSjdObj *sjd, const char *text) {
    ADXB_SetExtString(sjd->adxb, text);
}

/* Registers the function that is shown the decoded samples before they go to the output. */
// src: DW4 src/cri/adxsjd.c ADXSJD_EntryFltFunc
void ADXSJD_EntryFltFunc(AdxSjdObj *sjd, void (*func)(void *context, int ch, char *data, int len), void *context) {
    sjd->dfltfunc = func;
    sjd->dfltobj = context;
}

/* Registers the function that is called at the trap sample. */
// src: DW4 src/cri/adxsjd.c ADXSJD_EntryTrapFunc
void ADXSJD_EntryTrapFunc(AdxSjdObj *sjd, void (*func)(void *context), void *context) {
    sjd->dtrpfunc = func;
    sjd->dtrpobj = context;
}

/* Sets after how many samples the trap function is called; a negative number for never. */
// src: DW4 src/cri/adxsjd.c ADXSJD_SetTrapNumSmpl
void ADXSJD_SetTrapNumSmpl(AdxSjdObj *sjd, int value) {
    sjd->dtrpsmpl = value;
}

/* After how many samples the trap function is called. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetTrapNumSmpl
int ADXSJD_GetTrapNumSmpl(AdxSjdObj *sjd) {
    return sjd->dtrpsmpl;
}

/* Sets the count of samples towards the trap. */
// src: DW4 src/cri/adxsjd.c ADXSJD_SetTrapCnt
void ADXSJD_SetTrapCnt(AdxSjdObj *sjd, int value) {
    sjd->dtrpcnt = value;
}

/* The count of samples towards the trap. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetTrapCnt
int ADXSJD_GetTrapCnt(AdxSjdObj *sjd) {
    return sjd->dtrpcnt;
}

/* The cutoff frequency the prediction was made for. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetCof
int ADXSJD_GetCof(AdxSjdObj *sjd) {
    return ADXB_GetCof(sjd->adxb);
}

/* How many loops the header lists. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetNumLoop
int ADXSJD_GetNumLoop(AdxSjdObj *sjd) {
    return ADXB_GetNumLoop(sjd->adxb);
}

/* How many samples were put before the sound to start the loop on a whole block. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetLpInsNsmpl
int ADXSJD_GetLpInsNsmpl(AdxSjdObj *sjd) {
    return ADXB_GetLpInsNsmpl(sjd->adxb);
}

/* The sample the loop starts at. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetLpStartPos
int ADXSJD_GetLpStartPos(AdxSjdObj *sjd) {
    return ADXB_GetLpStartPos(sjd->adxb);
}

/* Where the loop starts, in bytes; 0 without a handle. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetLpStartOfst
int ADXSJD_GetLpStartOfst(AdxSjdObj *sjd) {
    if (sjd == 0) {
        return 0;
    }
    return ADXB_GetLpStartOfst(sjd->adxb);
}

/* The sample the loop ends at. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetLpEndPos
int ADXSJD_GetLpEndPos(AdxSjdObj *sjd) {
    return ADXB_GetLpEndPos(sjd->adxb);
}

/* Where the loop ends, in bytes. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetLpEndOfst
int ADXSJD_GetLpEndOfst(AdxSjdObj *sjd) {
    return ADXB_GetLpEndOfst(sjd->adxb);
}

/* The length of the header part with the data ID, the volume and the pan; 0 when there is none. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetAinfLen
int ADXSJD_GetAinfLen(AdxSjdObj *sjd) {
    return ADXB_GetAinfLen(sjd->adxb);
}

/* The volume the header asks for; 0 without one or before the header has been read. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetDefOutVol
short ADXSJD_GetDefOutVol(AdxSjdObj *sjd) {
    if (ADXB_GetAinfLen(sjd->adxb) > 0 && (sjd->stat == ADXSJD_STAT_DECODE || sjd->stat == ADXSJD_STAT_DECEND)) {
        return ADXB_GetDefOutVol(sjd->adxb);
    }
    return 0;
}

/* The pan the header asks for; -128 without one or before the header has been read. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetDefPan
short ADXSJD_GetDefPan(AdxSjdObj *sjd, int ch) {
    if (ADXB_GetAinfLen(sjd->adxb) > 0) {
        if (sjd->stat == ADXSJD_STAT_DECODE || sjd->stat == ADXSJD_STAT_DECEND) {
            return ADXB_GetDefPan(sjd->adxb, ch);
        }
    }
    return -128;
}

/* The data ID in the header; 0 without one or before the header has been read. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetDataId
char *ADXSJD_GetDataId(AdxSjdObj *sjd) {
    if (ADXB_GetAinfLen(sjd->adxb) > 0 && (sjd->stat == ADXSJD_STAT_DECODE || sjd->stat == ADXSJD_STAT_DECEND)) {
        return ADXB_GetDataId(sjd->adxb);
    }
    return 0;
}

/* The length of the header. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetHdrLen
int ADXSJD_GetHdrLen(AdxSjdObj *sjd) {
    return sjd->hdrlen;
}

/* The bits per sample of the data. */
// src: DW4 src/cri/adxsjd.c ADXSJD_GetFmtBps
int ADXSJD_GetFmtBps(AdxSjdObj *sjd) {
    return ADXB_GetFmtBps(sjd->adxb);
}

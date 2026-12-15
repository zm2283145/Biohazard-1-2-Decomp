// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdhdr.c */
/* CRI Sofdec headers (SFHDS): what the header at the start of a movie says about it.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdhdr.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/sfh.h"

typedef int (*SfhGetFn)(SfhHn *sfh, int *value);

typedef int (*SfhGetStmFn)(SfhHn *sfh, unsigned char id, int *value);

enum {
    MPS_STMID_PRV2 = 0x1BF
};

extern SfhHn sfhdr_sfh_work[SFH_MAX_HN];

int sfhds_IsPrvate2PketStart(unsigned char *p);
int sfhdr_SetHdr(SfdPly *hn, unsigned char *data, int size);
int sfhds_ReadLong(unsigned char *p);
void sfhds_CopyFhd(SfdHdrInf *dst, SfdHdrInf *src);
SfdHdrInf *sfhds_GetHd(SfdPly *hn);
void sfhds_DoProcessHdr(SfhHn *sfh, SfdHdrInf *hdr);
void sfhds_AnlyHead(SfhHn *sfh, SfdHdrInf *hdr);
void sfhds_AnlySys(SfhHn *sfh, SfdHdrMux *mux);
int sfhds_AnlyUsedStmid(SfhHn *sfh, int first, int last);
void sfhds_AnlyAudio(SfhHn *sfh, int id, SfdHdrAudio *audio);
void sfhds_AnlyVideo(SfhHn *sfh, int id, SfdHdrVideo *video);
int sfhds_CallN(SfhHn *sfh, SfhGetFn get);
int sfhds_CallS(SfhHn *sfh, int id, SfhGetStmFn get);
void sfhds_SetMvInf(SfdPly *hn);

/* Starts the header reader library. */
// src: DW4 src/cri/sfdhdr.c SFHDS_Init
void SFHDS_Init(void) {
    SFH_Init(SFH_MAX_HN, sfhdr_sfh_work);
}

/* Ends the header reader library. */
// src: DW4 src/cri/sfdhdr.c SFHDS_Finish
void SFHDS_Finish(void) {
    SFH_Finish();
}

/* Clears a header record. */
// src: DW4 src/cri/sfdhdr.c SFHDS_InitFhd
void SFHDS_InitFhd(SfdHdrInf *hdr) {
    hdr->valid = 0;
    hdr->verMajor = 0;
    hdr->verMinor = 0;
    hdr->muxRate = 0;
    hdr->size = 0;
}

/* Forgets a header. */
// src: DW4 src/cri/sfdhdr.c SFHDS_FinishFhd
void SFHDS_FinishFhd(SfdHdrInf *hdr) {
    hdr->valid = 0;
    hdr->muxRate = 0;
    hdr->size = 0;
}

/* Takes the Sofdec header from a packet of private stream 2, looking back from its data to the pack that holds it.
   Returns 1 when it is one; *set says whether the handle took it. */
// src: DW4 src/cri/sfdhdr.c SFHDS_SetHdr
int SFHDS_SetHdr(SfdPly *hn, int type, unsigned char *p, int size, int *set) {
    *set = 0;
    if (type != 2) {
        return 0;
    }
    p -= 6;
    size += 6;
    if (!sfhds_IsPrvate2PketStart(p)) {
        p -= 2;
        size += 2;
        if (!sfhds_IsPrvate2PketStart(p)) {
            return 0;
        }
    }
    p -= 12;
    size += 12;
    if (!SFHDS_IsSfdHeader(p, size)) {
        return 0;
    }
    *set = sfhdr_SetHdr(hn, p, size);
    return 1;
}

/* Whether a packet of private stream 2 starts here. */
// src: DW4 src/cri/sfdhdr.c sfhds_IsPrvate2PketStart
int sfhds_IsPrvate2PketStart(unsigned char *p) {
    return sfhds_ReadLong(p) == MPS_STMID_PRV2;
}

/* A big-endian word. */
// src: DW4 src/cri/sfdhdr.c sfhds_ReadLong
int sfhds_ReadLong(unsigned char *p) {
    return (((((p[0] << 8) | p[1]) << 8) | p[2]) << 8) | p[3];
}

/* Whether the data is a Sofdec header. */
// src: DW4 src/cri/sfdhdr.c SFHDS_IsSfdHeader
int SFHDS_IsSfdHeader(unsigned char *p, int size) {
    SfhHn *sfh;
    int ok;

    sfh = SFH_Create(p, size);
    if (sfh == 0) {
        return 0;
    }
    if (SFH_IsSfdHeader(sfh, &ok) == 0) {
        ok = 0;
    }
    SFH_Destroy(sfh);
    return ok;
}

/* Copies the handle's header to the seek record. */
// src: DW4 src/cri/sfdhdr.c sfhds_SetHdrSeek
void sfhds_SetHdrSeek(SfdPly *hn) {
    SfdHdrInf *rec = sfhds_GetHd(hn);

    if (rec != 0) {
        sfhds_CopyFhd(rec, &hn->hdr);
    }
}

/* Copies a header record. */
// src: DW4 src/cri/sfdhdr.c sfhds_CopyFhd
void sfhds_CopyFhd(SfdHdrInf *dst, SfdHdrInf *src) {
    *dst = *src;
}

/* Takes the movie's header from the seek record, if there is one, and reads its values again. */
// src: DW4 src/cri/sfdhdr.c SFHDS_ReprocessHdr
void SFHDS_ReprocessHdr(SfdPly *hn) {
    SfdHdrInf *hdr = &hn->hdr;
    SfdHdrInf *rec = sfhds_GetHd(hn);

    if (rec != 0) {
        sfhds_CopyFhd(hdr, rec);
        SFHDS_ProcessHdr(hdr);
        sfhds_SetMvInf(hn);
    }
}

/* Reads the values out of a header's bytes. */
// src: DW4 src/cri/sfdhdr.c SFHDS_ProcessHdr
void SFHDS_ProcessHdr(SfdHdrInf *hdr) {
    SfhHn *sfh;

    sfh = SFH_Create(hdr->data, hdr->size);
    if (sfh != 0) {
        sfhds_DoProcessHdr(sfh, hdr);
        SFH_Destroy(sfh);
    }
}

/* Reads the header's values: the version, the rate (negative before version 1.10), the streams it lists and the first
   audio and video stream. */
// src: DW4 src/cri/sfdhdr.c sfhds_DoProcessHdr
void sfhds_DoProcessHdr(SfhHn *sfh, SfdHdrInf *hdr) {
    int ok;
    int major;
    int minor;
    int muxRate;
    int version;

    if (SFH_IsSfdHeader(sfh, &ok) == 0) {
        ok = 0;
    }
    if (ok == 0) {
        return;
    }
    if (SFH_AnlyHdrToolVer(sfh, &major, &minor) == 0) {
        major = 0;
        minor = 0;
    }
    hdr->verMajor = major;
    hdr->verMinor = minor;
    version = major * 100 + minor;
    if (SFH_AnlyByteRate(sfh, &muxRate) == 0) {
        muxRate = 0;
    }
    if (version < 110) {
        muxRate = -muxRate;
    }
    hdr->muxRate = muxRate;
    sfhds_AnlyHead(sfh, hdr);
    sfhds_AnlySys(sfh, &hdr->mux);
    hdr->adxStm = sfhds_AnlyUsedStmid(sfh, 0xBD, 0xBD);
    hdr->prv2Stm = sfhds_AnlyUsedStmid(sfh, 0xBF, 0xBF);
    hdr->audioStm = sfhds_AnlyUsedStmid(sfh, 0xC0, 0xDF);
    hdr->videoStm = sfhds_AnlyUsedStmid(sfh, 0xE0, 0xEF);
    sfhds_AnlyAudio(sfh, hdr->audioStm, &hdr->audio);
    sfhds_AnlyVideo(sfh, hdr->videoStm, &hdr->video);
    hdr->valid = 1;
}

/* Reads the header's size, the kind of packs, the size of a packet's length field (2 when it is not given) and the size
   of a pack; the record's members have other names. */
// src: DW4 src/cri/sfdhdr.c sfhds_AnlyHead
void sfhds_AnlyHead(SfhHn *sfh, SfdHdrInf *hdr) {
    hdr->bitRate = sfhds_CallN(sfh, SFH_AnlyHdrSiz);
    hdr->sysType = sfhds_CallN(sfh, SFH_AnlyPackType);
    hdr->numStm = sfhds_CallN(sfh, SFH_AnlyPketSizLen);
    if (hdr->numStm == -1) {
        hdr->numStm = 2;
    }
    hdr->totalSize = sfhds_CallN(sfh, SFH_AnlyPackSiz);
}

/* Reads the header's counts of streams, the longest playing time of its audio and of its video, and the largest number
   of frames. */
// src: DW4 src/cri/sfdhdr.c sfhds_AnlySys
void sfhds_AnlySys(SfhHn *sfh, SfdHdrMux *mux) {
    mux->kind[0] = sfhds_CallN(sfh, SFH_AnlyNumElemTot);
    mux->kind[1] = sfhds_CallN(sfh, SFH_AnlyNumElemAud);
    mux->kind[2] = sfhds_CallN(sfh, SFH_AnlyNumElemVid);
    mux->kind[3] = sfhds_CallN(sfh, SFH_AnlyNumElemPrv);
    mux->numFrm = sfhds_CallN(sfh, SFH_AnlyMaxPlyLenAud);
    mux->totalTime = sfhds_CallN(sfh, SFH_AnlyMaxPlyLenVid);
    mux->timeUnit = sfhds_CallN(sfh, SFH_AnlyMaxFrmNum);
}

/* The first stream id from first to last that the header lists, or 0. */
// src: DW4 src/cri/sfdhdr.c sfhds_AnlyUsedStmid
int sfhds_AnlyUsedStmid(SfhHn *sfh, int first, int last) {
    int exist;
    int id;

    for (id = first; id <= last; id++) {
        if (SFH_IsExistStmId(sfh, (unsigned char)id, &exist) != 0 && exist != 0) {
            return id;
        }
    }
    return 0;
}

/* Reads the header's values for an audio stream, if there is one: the codec, the layer, the channels and the rate. */
// src: DW4 src/cri/sfdhdr.c sfhds_AnlyAudio
void sfhds_AnlyAudio(SfhHn *sfh, int id, SfdHdrAudio *audio) {
    if (id != 0) {
        audio->codec = sfhds_CallS(sfh, id, SFH_AnlyElemCodecAud);
        audio->nch = sfhds_CallS(sfh, id, SFH_AnlyElemLayer);
        audio->bps = sfhds_CallS(sfh, id, SFH_AnlyElemChNum);
        audio->sfreq = sfhds_CallS(sfh, id, SFH_AnlyElemSmpHz);
    }
}

/* Reads the header's values for a video stream, and the further ones when it has them. */
// src: DW4 src/cri/sfdhdr.c sfhds_AnlyVideo
void sfhds_AnlyVideo(SfhHn *sfh, int id, SfdHdrVideo *video) {
    int avail;

    video->codec = sfhds_CallS(sfh, id, SFH_AnlyElemCodecVid);
    video->bitRate = sfhds_CallS(sfh, id, SFH_AnlyElemBitRate);
    if (SFH_AnlyElemPicSz(sfh, id, &video->width, &video->height) == 0) {
        video->width = -1;
        video->height = -1;
    }
    video->frameRate = sfhds_CallS(sfh, id, SFH_AnlyElemPicRate);
    if (SFH_IsEffFtrInf(sfh, id, &avail) == 0) {
        avail = 0;
    }
    video->avail = avail != 0;
    if (avail == 0) {
        return;
    }
    video->picType = sfhds_CallS(sfh, id, SFH_AnlyFtrColType);
    video->profile = sfhds_CallS(sfh, id, SFH_AnlyFtrPicType);
    video->flag0 = sfhds_CallS(sfh, id, SFH_AnlyFtrFixFlg);
    video->flag4 = sfhds_CallS(sfh, id, SFH_AnlyFtrShcFixFlg);
    video->chroma = sfhds_CallS(sfh, id, SFH_AnlyFtrExpand);
    video->zFirst = sfhds_CallS(sfh, id, SFH_AnlyFtrGopN);
    video->zSecond = sfhds_CallS(sfh, id, SFH_AnlyFtrGopM);
}

/* A value of the header, or -1 when it does not give it. */
// src: DW4 src/cri/sfdhdr.c sfhds_CallN
int sfhds_CallN(SfhHn *sfh, SfhGetFn get) {
    int value;

    if (get(sfh, &value) != 0) {
        return value;
    }
    return -1;
}

/* A value the header has for a stream, or -1 when it does not give it. */
// src: DW4 src/cri/sfdhdr.c sfhds_CallS
int sfhds_CallS(SfhHn *sfh, int id, SfhGetStmFn get) {
    int value;

    if (get(sfh, id, &value) == 0) {
        return -1;
    }
    return value;
}

/* Takes the numbers of streams from the header. */
// src: DW4 src/cri/sfdhdr.c sfhds_SetMvInf
void sfhds_SetMvInf(SfdPly *hn) {
    SfdHdrMux *mux = &hn->hdr.mux;
    SfdMvInf *video = &hn->mvInf;

    video->audioBound = mux->kind[1];
    video->videoBound = mux->kind[2];
    video->privateBound = mux->kind[3];
}

/* The size of a packet's length field: 2 bytes. */
// src: DW4 src/cri/sfdhdr.c SFHDS_GetPketLenField
int SFHDS_GetPketLenField(void) {
    return 2;
}

/* The header's version times 100, or 0 before a header has been read. */
// src: DW4 src/cri/sfdhdr.c SFHDS_GetMuxVerNum
int SFHDS_GetMuxVerNum(void *sfd) {
    SfdPly *hn = sfd;
    SfdHdrInf *hdr = &hn->hdr;

    if (hdr->valid == 0) {
        return 0;
    }
    return hdr->verMajor * 100 + hdr->verMinor;
}

/* The colour type of the header's video stream; -1 without one. */
// src: DW4 src/cri/sfdhdr.c SFHDS_GetColType
int SFHDS_GetColType(void *sfd) {
    SfdPly *hn = sfd;
    SfdHdrVideo *video = &hn->hdr.video;

    if (hn->hdr.valid == 0) {
        return -1;
    }
    if (video->avail == 0) {
        return -1;
    }
    return video->picType;
}

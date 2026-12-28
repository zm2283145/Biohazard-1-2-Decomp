// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > sfdana.c */
/* CRI Sofdec: finding out from the start of a stream what it holds.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdana.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mps_ob.h" /* Outbreak's layout */
#include "cri/mcp.h"
#include "cri/string_2.h"
#include "cri/mpv_ob.h" /* Outbreak's layout */

typedef struct SfdMpaHdr {
    unsigned char layer;
    unsigned char protection;
    unsigned char bitrate;
    unsigned char sfreq;
    unsigned char padding;
    unsigned char priv;
    unsigned char mode;
    unsigned char modeExt;
    unsigned char copyright;
    unsigned char original;
    unsigned char emphasis;
} SfdMpaHdr;

extern char sfmps_handler[];
const int sfana_frame_rates[10] = { 0, 23976, 24000, 25000, 29970, 30000, 50000, 59940, 60000, 0 };
const int sfcre_aau_ch[4] = { 2, 2, 2, 1 };
const int sfana_mpa_sfreqs[4] = { 44100, 48000, 32000, 0 };
const int sfana_mpa_bitrates[4][16] = {
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
    { -1, 32, 40, 48, 56, 64, 80, 96, 112, 128, 160, 192, 224, 256, 320, -1 },
    { -1, 32, 48, 56, 64, 80, 96, 112, 128, 160, 192, 224, 256, 320, 384, -1 },
    { -1, 32, 64, 96, 128, 160, 192, 224, 256, 288, 320, 352, 384, 416, 448, -1 },
};
const int sfana_mpa_frame_samples[4] = { -1, 1152, 1152, 384 };
extern unsigned char sfana_adx_buf[2048];
extern SfdHdrInf sfcre_fhd;
extern SfdMpaHdr sfcre_aauhdr; /* the last header found */

int sfcre_AnalyPackSiz(unsigned char *buf, int size, int *muxRate);
void sfcre_AnalyMuxRate(unsigned char *pack, int size, int *muxRate);
void sfcre_AnalySfh(unsigned char *buf, int size, SfdAnaInf *inf);
void sfcre_ProcessHdr(unsigned char *p, int size, SfdHdrInf *hdr);
void sfcre_AnalyAudio(unsigned char *buf, int size, SfdAnaInf *inf);
unsigned char *sfcre_SearchMpsDelim(unsigned char *p, int size, int kind);
unsigned char *sfcre_GetPketData(unsigned char *pes, int size);
int sfcre_AnalyAdx(unsigned char *buf, int size, SfdAnaInf *inf);
int sfcre_AnalyAdxAlign4(unsigned char *buf, int size, SfdAnaInf *inf);
int sfana_ChkMpa(unsigned char *buf, int size, SfdAnaInf *inf);
unsigned char *sfcre_SerachMpaAau(SfdMpaHdr *hdr, unsigned char *p, int size);
void sfcre_ReadAauHdr(SfdMpaHdr *hdr, unsigned char *p);
int sfcre_AnalyMpv(unsigned char *buf, int size, SfdAnaInf *inf);

SfdMpaHdr sfcre_aauhdr = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

int SFADXT_Finish();
int SFADXT_Init();
int SFADXT_Pause();
int SFADXT_Seek();
int SFADXT_Standby();
int SFADXT_Start();
int SFADXT_Stop();
void SFADXT_AddRead();
void SFADXT_AddWrite();
void SFADXT_ExecServer();
void SFADXT_GetRead();
void SFADXT_GetWrite();
void Sofdec_audio_create_or_reuse_ADXT_and_install_child_interface_candidate();
void Sofdec_audio_release_or_save_ADXT_and_destroy_write_SJ_candidate();

SfdTrnFn sfadx_handler[14] = {
    SFADXT_Init, SFADXT_Finish, SFADXT_ExecServer,
    Sofdec_audio_create_or_reuse_ADXT_and_install_child_interface_candidate,
    Sofdec_audio_release_or_save_ADXT_and_destroy_write_SJ_candidate, SFADXT_Standby, SFADXT_Start, SFADXT_Stop,
    SFADXT_Pause, SFADXT_GetWrite, SFADXT_AddWrite, SFADXT_GetRead, SFADXT_AddRead, SFADXT_Seek,
};

#ifdef VERSION_F2
char sfmpv_handler[56] = {
    -24, -66, 22, 0, -48, -65, 22, 0, -16, -65, 22, 0, 88, -12, 22, 0, -8, -7, 22, 0, -128, -5, 22, 0, -120, -5, 22,
    0, -112, -5, 22, 0, -104, -5, 22, 0, -96, -5, 22, 0, -64, -5, 22, 0, -32, -5, 22, 0, -112, -3, 22, 0, -72, -2, 22,
    0,
};
#else
char sfmpv_handler[56] = {
    104, -65, 22, 0, 80, -64, 22, 0, 112, -64, 22, 0, -40, -12, 22, 0, 120, -6, 22, 0, 0, -4, 22, 0, 8, -4, 22, 0, 16,
    -4, 22, 0, 24, -4, 22, 0, 32, -4, 22, 0, 64, -4, 22, 0, 96, -4, 22, 0, 16, -2, 22, 0, 56, -1, 22, 0,
};
#endif

/* Clears the description of a stream. */
// src: DW4 src/cri/sfdana.c sfcre_SetDflCreInf
void sfcre_SetDflCreInf(SfdAnaInf *inf) {
    memset(inf, 0, sizeof(SfdAnaInf));
    inf->found = 0;
    inf->isAv = 0;
    inf->system = 0;
    inf->video = 0;
    inf->audio = 0;
    inf->packSize = 0;
    inf->width = 0;
    inf->height = 0;
    inf->bps = 0;
    inf->frameRate = 0;
    inf->vbvSize = 0;
    inf->nch = 0;
    inf->sfreq = 0;
}

/* Describes a system stream: the size of its packs, its bit rate, its audio and its video. 0 when the data is not
   one. */
// src: DW4 src/cri/sfdana.c sfcre_AnalyMps
int sfcre_AnalyMps(unsigned char *buf, int size, SfdAnaInf *inf) {
    int muxRate;
    int packSize;

    packSize = sfcre_AnalyPackSiz(buf, size, &muxRate);
    if (packSize == 0) {
        return 0;
    }
    inf->packSize = packSize;
    if (packSize == -1) {
        return 1;
    }
    if (muxRate > 0) {
        inf->bps = muxRate * 50;
    }
    inf->system = sfmps_handler;
    sfcre_AnalySfh(buf, size, inf);
    sfcre_AnalyAudio(buf, size, inf);
    sfcre_AnalyMpv(buf, size, inf);
    return 1;
}

/* The distance between pack headers, from the first three; 0 with fewer, -1 when they are not evenly spaced. */
// src: DW4 src/cri/sfdana.c sfcre_AnalyPackSiz
int sfcre_AnalyPackSiz(unsigned char *buf, int size, int *muxRate) {
    unsigned char *first;
    unsigned char *second;
    unsigned char *third;
    int offset;
    int rest;
    int gap;

    *muxRate = 0;
    first = sfcre_SearchMpsDelim(buf, size, MPS_SC_PACK);
    offset = first - buf;
    rest = size - offset;
    if (first == 0) {
        return 0;
    }
    second = sfcre_SearchMpsDelim(first + 1, rest - 1, MPS_SC_PACK);
    if (second == 0) {
        return 0;
    }
    third = sfcre_SearchMpsDelim(second + 1, size - (second - buf) - 1, MPS_SC_PACK);
    if (third == 0) {
        return 0;
    }
    gap = second - first;
    if (gap != third - second) {
        return -1;
    }
    if (offset % gap != 0) {
        return -1;
    }
    sfcre_AnalyMuxRate(first, rest, muxRate);
    return gap;
}

/* Looks for the Sofdec header in the first four packs and takes the bit rate from it. */
// src: DW4 src/cri/sfdana.c sfcre_AnalySfh
void sfcre_AnalySfh(unsigned char *buf, int size, SfdAnaInf *inf) {
    int packSize = inf->packSize;
    int i;
    SfdHdrInf *hdr;

    for (i = 0; ; i++) {
        if (SFHDS_IsSfdHeader(buf, size) != 0) {
            break;
        }
        size -= packSize;
        buf += packSize;
        if (i >= 3 || size <= 0) {
            return;
        }
    }
    hdr = &sfcre_fhd;
    sfcre_ProcessHdr(buf, size, hdr);
    if (hdr->valid == 0) {
        return;
    }
    if (hdr->muxRate > 0) {
        inf->bps = hdr->muxRate;
    }
}

/* Reads up to 2 KiB as a Sofdec header. */
// src: DW4 src/cri/sfdana.c sfcre_ProcessHdr
void sfcre_ProcessHdr(unsigned char *p, int size, SfdHdrInf *hdr) {
    int n = size < 2049 ? size : 2048;

    MEM_Copy(hdr->data, p, n);
    hdr->size = n;
    SFHDS_ProcessHdr(hdr);
}

/* Looks for ADX or MPEG audio in the audio packets of a system stream. */
// src: DW4 src/cri/sfdana.c sfcre_AnalyAudio
void sfcre_AnalyAudio(unsigned char *buf, int size, SfdAnaInf *inf) {
    unsigned char *end = buf + size;
    int packSize = inf->packSize;
    unsigned char *pes;
    unsigned char *data;
    int n;
    int skip;

    while (size > 0) {
        pes = sfcre_SearchMpsDelim(buf, size, MPS_SC_PES);
        if (pes == 0) {
            break;
        }
        if ((unsigned char)(pes[3] + 64) < 32) {
            data = sfcre_GetPketData(pes, end - pes);
            n = packSize;
            if (end - data < n) {
                n = end - data;
            }
            if (sfcre_AnalyAdx(data, n, inf) != 0) {
                break;
            }
            if (sfana_ChkMpa(data, n, inf) != 0) {
                break;
            }
        }
        skip = pes - buf + 1;
        buf += skip;
        size -= skip;
    }
}

/* Finds the next start code of a kind; 0 when there is none. */
// src: DW4 src/cri/sfdana.c sfcre_SearchMpsDelim
unsigned char *sfcre_SearchMpsDelim(unsigned char *p, int size, int kind) {
    while (size >= 4) {
        if (MPS_GetStartCodeKind(p) == kind) {
            return p;
        }
        size--;
        p++;
    }
    return 0;
}

/* Where a packet's data starts. */
// src: DW4 src/cri/sfdana.c sfcre_GetPketData
unsigned char *sfcre_GetPketData(unsigned char *pes, int size) {
    MpsHn *mps;
    int consumed;
    int flags;

    mps = MPS_Create();
    if (mps == 0) {
        return pes + (size < 7 ? size : 6);
    }
    MPS_DecodeChunk(mps, pes, size, &consumed, &flags);
    MPS_Destroy(mps);
    return pes + consumed;
}

/* Looks for an ADX header at each of the four byte positions. */
// src: DW4 src/cri/sfdana.c sfcre_AnalyAdx
int sfcre_AnalyAdx(unsigned char *buf, int size, SfdAnaInf *inf) {
    if (sfcre_AnalyAdxAlign4(buf, size, inf) != 0) {
        return 1;
    }
    if (sfcre_AnalyAdxAlign4(buf + 2, size - 2, inf) != 0) {
        return 1;
    }
    if (sfcre_AnalyAdxAlign4(buf + 1, size - 1, inf) != 0) {
        return 1;
    }
    return sfcre_AnalyAdxAlign4(buf + 3, size - 3, inf) != 0;
}

/* Looks for an ADX header at every fourth byte of the first 2 KiB and takes the channels and the rate from it. */
// src: DW4 src/cri/sfdana.c sfcre_AnalyAdxAlign4
int sfcre_AnalyAdxAlign4(unsigned char *buf, int size, SfdAnaInf *inf) {
    unsigned char *p;
    int hdrSize;

    if (size > 2048) {
        size = 2048;
    }
    memcpy(sfana_adx_buf, buf, size);
    p = sfana_adx_buf;
    for (; size > 0; size -= 4, p += 4) {
        if (SFADXT_IsHeader(p, size, &hdrSize) != 0) {
            inf->audio = sfadx_handler;
            inf->nch = p[7];
            inf->sfreq = (p[8] << 24) | (p[9] << 16) | (p[10] << 8) | p[11];
            return 1;
        }
    }
    return 0;
}

/* The bit rate of the first MPEG audio frame, in bits per second; -1 when there is none. */
// src: DW4 src/cri/sfdana.c SFCRE_AnalyMpaBitrate
int SFCRE_AnalyMpaBitrate(unsigned char *p, int size) {
    SfdMpaHdr hdr;
    int kbps;

    if (sfcre_SerachMpaAau(&hdr, p, size) == 0) {
        return -1;
    }
    kbps = sfana_mpa_bitrates[hdr.layer][hdr.bitrate];
    if (kbps == -1) {
        return -1;
    }
    return kbps * 1000;
}

/* The size in bytes of the first MPEG audio frame; -1 when there is none. */
// src: DW4 src/cri/sfdana.c SFCRE_AnalyAauSiz
int SFCRE_AnalyAauSiz(unsigned char *p, int size) {
    SfdMpaHdr hdr;
    int kbps;

    if (sfcre_SerachMpaAau(&hdr, p, size) == 0) {
        return -1;
    }
    kbps = sfana_mpa_bitrates[hdr.layer][hdr.bitrate];
    if (kbps == -1) {
        return -1;
    }
    return sfana_mpa_frame_samples[hdr.layer] * kbps * 1000 / (sfana_mpa_sfreqs[hdr.sfreq] * 8);
}

/* Looks for an MPEG audio frame and takes the channels and the rate from a layer II one at the first sampling rate. */
// src: DW4 src/cri/sfdana.c sfana_ChkMpa
int sfana_ChkMpa(unsigned char *buf, int size, SfdAnaInf *inf) {
    SfdMpaHdr hdr;

    if (sfcre_SerachMpaAau(&hdr, buf, size) == 0) {
        return 0;
    }
    if (hdr.layer == 2 && hdr.bitrate != 0 && hdr.sfreq == 0) {
        inf->nch = sfcre_aau_ch[hdr.mode];
        inf->sfreq = sfana_mpa_sfreqs[hdr.sfreq];
    }
    sfcre_aauhdr = hdr;
    return 1;
}

/* Finds the next MPEG audio frame with usable values and reads its header. */
// src: DW4 src/cri/sfdana.c sfcre_SerachMpaAau
unsigned char *sfcre_SerachMpaAau(SfdMpaHdr *hdr, unsigned char *p, int size) {
    for (; size >= 4; size--, p++) {
        if (p[0] == 0xFF && (p[1] & 0xF8) == 0xF8) {
            sfcre_ReadAauHdr(hdr, p);
            if (hdr->layer != 0 && hdr->bitrate != 15 && hdr->sfreq != 3) {
                return p;
            }
        }
    }
    return 0;
}

/* Splits an MPEG audio frame header into its fields. */
// src: DW4 src/cri/sfdana.c sfcre_ReadAauHdr
void sfcre_ReadAauHdr(SfdMpaHdr *hdr, unsigned char *p) {
    unsigned char b1 = p[1];
    unsigned char b2 = p[2];
    unsigned char b3 = p[3];

    hdr->layer = (b1 >> 1) & 3;
    hdr->protection = b1 & 1;
    hdr->bitrate = b2 >> 4;
    hdr->sfreq = (b2 >> 2) & 3;
    hdr->padding = (b2 >> 1) & 1;
    hdr->priv = b2 & 1;
    hdr->mode = b3 >> 6;
    hdr->modeExt = (b3 >> 4) & 3;
    hdr->copyright = (b3 >> 3) & 1;
    hdr->original = (b3 >> 2) & 1;
    hdr->emphasis = b3 & 3;
}

/* The first sequence header with a valid frame rate gives the picture size, the bit rate and the decoder's buffer
   size. */
// src: DW4 src/cri/sfdana.c sfcre_AnalyMpv
int sfcre_AnalyMpv(unsigned char *buf, int size, SfdAnaInf *inf) {
    unsigned char *seq;
    unsigned char b4, b5, b6, b7, b8, b9, b10, b11;
    int used;

    while (size > 0) {
        seq = MPV_SearchDelim(buf, size, 64);
        if (seq == 0) {
            return 0;
        }
        used = seq - buf;
        used++;
        size -= used;
        buf += used;
        b4 = seq[4];
        b5 = seq[5];
        b6 = seq[6];
        b7 = seq[7];
        b8 = seq[8];
        b9 = seq[9];
        b10 = seq[10];
        b11 = seq[11];
        if ((b7 >> 4) == 0) {
            continue;
        }
        b7 &= 0xF;
        if (b7 < 1 || b7 > 8) {
            continue;
        }
        if ((b10 >> 5) & 1) {
            inf->width = (b4 << 4) | (b5 >> 4);
            inf->height = ((b5 & 0xF) << 8) | b6;
            if (inf->bps == 0) {
                inf->bps = ((b8 << 10) | (b9 << 2) | (b10 >> 6)) * 50;
            }
            inf->frameRate = sfana_frame_rates[b7];
            inf->video = sfmpv_handler;
            inf->vbvSize = (((b10 & 0x1F) << 5) | (b11 >> 3)) << 11;
            break;
        }
    }
    return 1;
}

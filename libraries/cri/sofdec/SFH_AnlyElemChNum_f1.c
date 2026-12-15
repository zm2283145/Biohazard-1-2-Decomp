// cc: ee-gcc2.96 -O2 -g2
/* FILE 1 ONLY | libraries > cri > sofdec > SFH_AnlyElemChNum_f1.c */
/* CRI Sofdec movies: the channel count of one stream in a movie header.
   From a matched decomp.me scratch (decomp.me/scratch/K2NYI). */
#define FALSE	(0)
#define TRUE	(1)

typedef unsigned char Uint8;
typedef int Sint32;
typedef Sint32 Bool;

typedef struct {
    char buffer[0xC];
} SfhFname;

typedef struct {
    char buffer[0xC];
} SfhTimestamp;

typedef enum {
	SFH_STREAM_AUDIO		= 0xC0,
	SFH_STREAM_VIDEO		= 0xE0,
} SfhStreamType;

typedef struct {
    /* 0x0  */ SfhFname filename;
    /* 0xC  */ SfhTimestamp timestamp;
    /* 0x18 */ Uint8 streamId;
    /* 0x19 */ Uint8 codec;
    /* 0x1A */ Uint8 layer;
    /* 0x1B */ Uint8 channel_num;
    /* 0x1C */ Sint32 sampleHz;
    /* 0x20 */ Uint8 isEnableAudFtr;
    /* 0x21 */ char reserved[0x1F];
} SFD_AUDIO_STREAM_HEADER;

typedef struct {
    /* 0x0  */ SfhFname filename;
    /* 0xC  */ SfhTimestamp timestamp;
    /* 0x18 */ Uint8 streamId;
    /* 0x19 */ char reserved[0x27]; /* Data here depends on stream ID */
} SFD_STREAM_HEADER;

#define STM_HDR_AUD(stream_hdr) ((SFD_AUDIO_STREAM_HEADER*)stream_hdr)

typedef struct {
    Sint32 status;
    void* header_data;
    Sint32 data_size;
    Sint32 sfm_version;
} SfhObj;

typedef SfhObj *Sfh;

/* Reads the channel count of an audio stream. 0 when the header has no such stream or it is not audio. */
// src: DECOMPME K2NYI.c SFH_AnlyElemChNum
Bool SFH_AnlyElemChNum(Sfh sfh, Uint8 stream_id, Sint32* elem_ch_num) {
    SFD_STREAM_HEADER* stream_hdr = getElemInfPtr(sfh, stream_id);
    if (stream_hdr) {
        if (chkStmId(stream_id) != SFH_STREAM_AUDIO) {
            return FALSE;
        }
        *elem_ch_num = STM_HDR_AUD(stream_hdr)->channel_num;
        return TRUE;
    }
    return stream_hdr;
}

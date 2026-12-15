// cc: ee-gcc2.96 -O2 -g2
/* FILE 1 ONLY | libraries > cri > sofdec > SFH_AnlyElemCodecAud_f1.c */
/* CRI Sofdec movies: the audio codec of one stream in a movie header.
   From a matched decomp.me scratch (decomp.me/scratch/ltCoc). */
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
    /* 0x1B */ Uint8 channelNumber;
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

typedef struct {
    Sint32 status;
    void* header_data;
    Sint32 data_size;
    Sint32 sfm_version;
} SfhObj;

typedef SfhObj *Sfh;

#define STREAM_HEADER_AUDIO(stream_hdr) ((SFD_AUDIO_STREAM_HEADER*)stream_hdr)

/* Reads the codec of an audio stream. 0 when the header has no such stream or it is not audio. */
// src: DECOMPME ltCoc.c SFH_AnlyElemCodecAud
Bool SFH_AnlyElemCodecAud(Sfh sfh, Uint8 stream_id, Sint32* codec_aud) {
    SFD_STREAM_HEADER* stream_hdr = getElemInfPtr(sfh, stream_id);
    if (stream_hdr) {
        if (chkStmId(stream_id) != SFH_STREAM_AUDIO) {
            return FALSE;
        }
        *codec_aud = STREAM_HEADER_AUDIO(stream_hdr)->codec;
        return TRUE;
    }
    return stream_hdr;
}

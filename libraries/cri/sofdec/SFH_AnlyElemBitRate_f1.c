// cc: ee-gcc2.96 -O2 -g2
/* FILE 1 ONLY | libraries > cri > sofdec > SFH_AnlyElemBitRate_f1.c */
/* CRI Sofdec movies: the bit rate of one stream in a movie header.
   From a matched decomp.me scratch (decomp.me/scratch/sGXlo). */
#define FALSE	(0)
#define TRUE	(1)

typedef unsigned char Uint8;
typedef short unsigned int Uint16;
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
    /* 0x18 */ Uint8 stream_id;
    /* 0x19 */ Uint8 codec;
    /* 0x1A */ Uint16 bit_rate;

    /* 12 bits of width, then 12 bits of height */
    /* 0x1C */ Uint8 pic_width;
    /* 0x1D */ Uint8 pic_width_height;
    /* 0x1E */ Uint8 pic_height;

    /* 0x1F */ Uint8 pic_rate_type;
    /* 0x20 */ Uint8 is_enable_vid_ftr;
    /* 0x21 */ Uint8 col_type;
    /* 0x22 */ Uint8 pic_type;
    /* 0x23 */ Uint8 flags; /* Fix flag: 0x1, Shc Fix flag: 0x10 */
    /* 0x24 */ Uint8 ftr_expand;
    /* 0x25 */ Uint8 gop_n;
    /* 0x26 */ Uint8 gop_m;
    /* 0x27 */ char reserved[0x19];
} SFD_VIDEO_STREAM_HEADER;

typedef struct {
    /* 0x0  */ SfhFname filename;
    /* 0xC  */ SfhTimestamp timestamp;
    /* 0x18 */ Uint8 streamId;
    /* 0x19 */ char reserved[0x27]; /* Data here depends on stream ID */
} SFD_STREAM_HEADER;

#define STM_HDR_VID(stream_hdr) ((SFD_VIDEO_STREAM_HEADER*)stream_hdr)

typedef struct {
    Sint32 status;
    void* header_data;
    Sint32 data_size;
    Sint32 sfm_version;
} SfhObj;

typedef SfhObj *Sfh;

/* Reads the bit rate of a video stream (0 when the header holds 0xFFFF). 0 when the header has no such stream or it
   is not video. */
// src: DECOMPME sGXlo.c SFH_AnlyElemBitRate
Bool SFH_AnlyElemBitRate(Sfh sfh, Uint8 stream_id, Sint32* elem_bit_rate) {
    Sint32 bit_rate;
    SFD_STREAM_HEADER* stream_hdr = getElemInfPtr(sfh, stream_id);
    if (stream_hdr) {
        if (chkStmId(stream_id) != SFH_STREAM_VIDEO) {
            return FALSE;
        }
        bit_rate = STM_HDR_VID(stream_hdr)->bit_rate;
        *elem_bit_rate = ((bit_rate ^ 0xFFFF) == 0) ? 0 : bit_rate;
        return TRUE;
    }
    return stream_hdr;
}

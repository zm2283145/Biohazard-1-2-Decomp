// cc: ee-gcc2.96 -O2 -g2
/* FILE 2 ONLY | libraries > cri > sofdec > SFH_AnlySfdTimStmp_f2.c */
/* CRI Sofdec movies: the time stamp in a movie header.
   From a matched decomp.me scratch (decomp.me/scratch/yomrq). */
#define TRUE	(1)

typedef unsigned char Uint8;
typedef short int Sint16;
typedef int Sint32;
typedef Sint32 Bool;

typedef struct {
    char buffer[0xC];
} SfhTimestamp;

typedef struct {
    char buffer[0x20];
} SfhToolInfo;

typedef struct {
    char buffer[0x40];
} SfhComment;

typedef struct {
    /* 0x0  */ char filename[0xC];
    /* 0xC  */ char timestampStr[0xC];
    /* 0x18 */ Uint8 streamId;
    /* 0x19 */ char reserved[0x27]; /* Data here depends on stream ID */
} SFD_STREAM_HEADER;

typedef struct {
    /* 0x0 */ Sint32 header_size;
    /* 0x4 */ Uint8 pack_type;
    char _pad_0x5[0x3];
    /* 0x8 */ Sint16 pack_size_len;
    char _pad_0xA[0x2];
    /* 0xC */ Sint32 pack_size;
} SFD_PACKET_HEADER;

typedef struct {
    /* 0x0 */ Uint8 num_elem_total;
    /* 0x1 */ Uint8 num_elem_audio;
    /* 0x2 */ Uint8 num_elem_video;
    /* 0x3 */ Uint8 num_elem_prv;
    /* 0x4 */ Sint32 byte_rate;
    /* 0x8 */ Sint32 max_ply_len_audio;
    /* 0xC */ Sint32 max_ply_len_video;
    /* 0x10 */ Sint32 max_frame_num;
} SFD_ELEM_HEADER;

typedef struct {
    /* 0x0  */ char field_0x0[0x20];
    /* 0x20 */ char signature[0x20];
    /* 0x40 */ char filename[0xC];
    /* 0x4C */ SfhTimestamp timestamp;
    /* 0x58 */ char reserved_0x58[0x8];
    /* 0x60 */ SfhToolInfo tool_inf;
    /* 0x80 */ SFD_PACKET_HEADER hdr_pket;
    /* 0x90 */ char field_0x90[0x20];
    /* 0xB0 */ SFD_ELEM_HEADER hdr_elem;
    /* 0xC4 */ char field_0xc4[0x1C];
    /* 0xE0 */ SfhComment comment;
    /* 0x120 */ char field_0x120[0x60];
    /* 0x180 */ SFD_STREAM_HEADER streamHeaders[0x1A];
} SFD_HEADER;

typedef struct {
    Sint32 status;
    SFD_HEADER* header_data;
    Sint32 data_size;
    Sint32 sfm_version;
} SfhObj;

/* Copies the movie's time stamp out with an ending zero byte. 0 when the header is not one this version reads. */
// src: DECOMPME yomrq.c SFH_AnlySfdTimStmp
Bool SFH_AnlySfdTimStmp(SfhObj* sfh, SfhTimestamp* timstmp) {
    Bool is_ok;
    SFD_HEADER* hdr;
    SfhTimestamp* timestamp_data;

    hdr = sfh->header_data;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        is_ok = TRUE;
        memset(timstmp, 0, sizeof(SfhTimestamp) + 1);
        timestamp_data = &hdr->timestamp;
        *timstmp = *timestamp_data;
    }
    return is_ok;
}

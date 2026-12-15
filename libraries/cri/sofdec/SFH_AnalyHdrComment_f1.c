// cc: ee-gcc2.96 -O2
/* FILE 1 ONLY | libraries > cri > sofdec > SFH_AnalyHdrComment_f1.c */
/* CRI Sofdec movies: the comment in a movie header.
   From a matched decomp.me scratch (decomp.me/scratch/gSKzg). */
#define TRUE	(1)

typedef unsigned char Uint8;
typedef short int Sint16;
typedef int Sint32;
typedef Sint32 Bool;

typedef struct {
    /* 0x0  */ char filename[0xC];
    /* 0xC  */ char timestampStr[0xC];
    /* 0x18 */ Uint8 streamId;
    /* 0x19 */ char reserved[0x27]; /* Data here depends on stream ID */
} SFD_STREAM_HEADER;

typedef struct {
    /* 0x0 */ Sint32 header_size;
    /* 0x4 */ Uint8 pack_type;
    char _pad1[3];
    /* 0x8 */ Sint16 pack_size_len;
    char _pad[2];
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
    char buffer[0x40];
} SfhComment;

typedef struct {
    /* 0x0  */ char field_0x0[0x20];
    /* 0x20 */ char signature[0x20];
    /* 0x40 */ char filename[0xC];
    /* 0x4C */ char timestampStr[0xC];
    /* 0x58 */ char reserved_0x58[0x8];
    /* 0x60 */ char sfmVersionStr[0x20];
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

/* Copies the header's comment out with an ending zero byte. 0 when the header is not one this version reads. */
// src: DECOMPME gSKzg.c SFH_AnalyHdrComment
Bool SFH_AnalyHdrComment(SfhObj* sfh, SfhComment* comment) {
    Bool is_ok;
    SfhComment* data = &sfh->header_data->comment;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        memset(comment, 0, sizeof(SfhComment) + 1);
        *comment = *data;
        return TRUE;
    }
    return is_ok;
}

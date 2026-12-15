// cc: ee-gcc2.96 -O2 -g2
/* FILE 2 ONLY | libraries > cri > sofdec > SFH_AnlyElemPicRate_f2.c */
/* From a matched decomp.me scratch (decomp.me/scratch/NXrCB): NXrCB.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define FALSE (0)
#define TRUE (1)

typedef unsigned char Uint8;
typedef int Sint32;
typedef unsigned short Uint16;
typedef struct SfhObj *Sfh; /* a header being read */

/* one stream's entry in the Sofdec header, for a video stream */
typedef struct {
    /* 0x00 */ char filename[0xC];
    /* 0x0C */ char timestamp[0xC];
    /* 0x18 */ Uint8 stream_id;
    /* 0x19 */ Uint8 codec;
    /* 0x1A */ Uint16 bit_rate;
    /* 0x1C */ Uint8 pic_width;        /* the width's upper 8 bits */
    /* 0x1D */ Uint8 pic_width_height; /* the width's lower 4 bits, the height's upper 4 */
    /* 0x1E */ Uint8 pic_height;       /* the height's lower 8 bits */
    /* 0x1F */ Uint8 pic_rate_type;
    /* 0x20 */ Uint8 is_enable_vid_ftr;
    /* 0x21 */ Uint8 col_type;
    /* 0x22 */ Uint8 pic_type;
    /* 0x23 */ Uint8 flags; /* 0x01 fix flag, 0x10 Shc fix flag */
    /* 0x24 */ Uint8 ftr_expand;
    /* 0x25 */ Uint8 gop_n;
    /* 0x26 */ Uint8 gop_m;
    /* 0x27 */ char reserved[0x19];
} SFD_VIDEO_STREAM_HEADER; /* 0x40 */

#define SFH_STREAM_VIDEO 0xE0

SFD_VIDEO_STREAM_HEADER *getElemInfPtr(Sfh sfh, Sint32 stream_id);
Sint32 chkStmId(Sint32 stream_id);
Sint32 getPicRate(Sint32 pic_rate_type);

/* Reads a video stream's picture rate from a Sofdec header. Returns 0 for another kind of stream or an unknown one. */
// src: DECOMPME NXrCB.c SFH_AnlyElemPicRate
Sint32 SFH_AnlyElemPicRate(Sfh sfh, Uint8 stream_id, Sint32 *elem_pic_rate)  {
    SFD_VIDEO_STREAM_HEADER *stream_hdr = getElemInfPtr(sfh, stream_id);
    if (stream_hdr) {
        if (chkStmId(stream_id) != SFH_STREAM_VIDEO) {
            return FALSE;
        }
        *elem_pic_rate = getPicRate(stream_hdr->pic_rate_type);
        return TRUE;
    }
    return (Sint32)stream_hdr;
}

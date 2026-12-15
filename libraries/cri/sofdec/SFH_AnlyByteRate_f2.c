// cc: ee-gcc2.96 -O2 -g2
/* FILE 2 ONLY | libraries > cri > sofdec > SFH_AnlyByteRate_f2.c */
/* From a matched decomp.me scratch (decomp.me/scratch/EPPaC): EPPaC.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define FALSE (0)
#define TRUE (1)

typedef unsigned char Uint8;
typedef int Sint32;

typedef struct {
    /* 0x00 */ Uint8 num_elem_total;
    /* 0x01 */ Uint8 num_elem_audio;
    /* 0x02 */ Uint8 num_elem_video;
    /* 0x03 */ Uint8 num_elem_prv;
    /* 0x04 */ Sint32 byte_rate;
} SFD_ELEM_HEADER;

/* the Sofdec header, up to the byte rate */
typedef struct {
    /* 0x00 */ char pad0[0xB0];
    /* 0xB0 */ SFD_ELEM_HEADER hdr_elem;
} SFD_HEADER;

typedef struct {
    Sint32 status;
    SFD_HEADER *header_data;
    Sint32 data_size;
    Sint32 sfm_version;
} SfhObj;

Sint32 isEffectiveVer(SfhObj *sfh);

/* Reads the movie's byte rate from a Sofdec header. Returns 0 for an unsupported header version or one older than
   0x6E. */
// src: DECOMPME EPPaC.c SFH_AnlyByteRate
Sint32 SFH_AnlyByteRate(SfhObj *sfh, Sint32 *byte_rate)  {
    Sint32 is_ok;
    SFD_ELEM_HEADER *data = &sfh->header_data->hdr_elem;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        if (sfh->sfm_version < 0x6E) {
            return FALSE;
        }
        *byte_rate = data->byte_rate;
        return TRUE;
    }
    return is_ok;
}

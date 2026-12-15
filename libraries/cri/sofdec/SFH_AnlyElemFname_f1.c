// cc: ee-gcc2.96 -O2 -g2
/* FILE 1 ONLY | libraries > cri > sofdec > SFH_AnlyElemFname_f1.c */
/* CRI Sofdec movies: the file name of one stream in a movie header.
   From a matched decomp.me scratch (decomp.me/scratch/69UDq). */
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

/* Copies the source file name of a stream out with an ending zero byte. 0 when the header has no such stream. */
// src: DECOMPME 69UDq.c SFH_AnlyElemFname
Bool SFH_AnlyElemFname(Sfh sfh, Uint8 stream_id, SfhFname* fname) {
    SFD_STREAM_HEADER* stream_hdr = getElemInfPtr(sfh, stream_id);
    if (stream_hdr) {
        memset(fname, 0, sizeof(SfhFname) + 1);
        *fname = stream_hdr->filename;
        return TRUE;
    }
    return stream_hdr;
}

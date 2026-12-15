// cc: ee-gcc2.96 -O2
/* FILE 1 ONLY | libraries > cri > sofdec > SFH_AnlyElemTimStmp_f1.c */
/* CRI Sofdec movies: the time stamp of one stream in a movie header.
   From a matched decomp.me scratch (decomp.me/scratch/qDzlI). */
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

/* Copies the time stamp of a stream out with an ending zero byte. 0 when the header has no such stream. */
// src: DECOMPME qDzlI.c SFH_AnlyElemTimStmp
Bool SFH_AnlyElemTimStmp(Sfh sfh, Uint8 stream_id, SfhTimestamp* timstmp) {
    SFD_STREAM_HEADER* stream_hdr = getElemInfPtr(sfh, stream_id);
    if (stream_hdr) {
        memset(timstmp, 0, sizeof(SfhTimestamp) + 1);
        *timstmp = stream_hdr->timestamp;
        return TRUE;
    }
    return stream_hdr;
}

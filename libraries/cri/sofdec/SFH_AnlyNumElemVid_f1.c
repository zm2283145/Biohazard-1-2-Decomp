// cc: ee-gcc2.96 -O2
/* FILE 1 ONLY | libraries > cri > sofdec > SFH_AnlyNumElemVid_f1.c */
/* CRI Sofdec movies: the video stream count in a movie header.
   From a matched decomp.me scratch (decomp.me/scratch/k2Nus). */
#define TRUE	(1)

typedef unsigned char Uint8;
typedef int Sint32;
typedef Sint32 Bool;

typedef struct {
    Sint32 status;
    void* header_data;
    Sint32 data_size;
    Sint32 sfm_version;
} SfhObj;

/* Reads how many video streams the movie has. 0 when the header is not one this version reads. */
// src: DECOMPME k2Nus.c SFH_AnlyNumElemVid
Bool SFH_AnlyNumElemVid(SfhObj* sfh, Sint32* num_elem_vid) {
    Bool is_ok;
    void* data = sfh->header_data + 0xB0;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        *num_elem_vid = *(Uint8*)(data + 0x2);
        return TRUE;
    }
    return is_ok;
}

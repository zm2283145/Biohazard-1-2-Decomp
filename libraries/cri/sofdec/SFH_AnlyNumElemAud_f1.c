// cc: ee-gcc2.96 -O2
/* FILE 1 ONLY | libraries > cri > sofdec > SFH_AnlyNumElemAud_f1.c */
/* CRI Sofdec movies: the audio stream count in a movie header.
   From a matched decomp.me scratch (decomp.me/scratch/VlkpF). */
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

/* Reads how many audio streams the movie has. 0 when the header is not one this version reads. */
// src: DECOMPME VlkpF.c SFH_AnlyNumElemAud
Bool SFH_AnlyNumElemAud(SfhObj* sfh, Sint32* num_elem_aud) {
    Bool is_ok;
    void* data = sfh->header_data + 0xB0;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        *num_elem_aud = *(Uint8*)(data + 0x1);
        return TRUE;
    }
    return is_ok;
}

// cc: ee-gcc2.96 -O2
/* FILE 2 ONLY | libraries > cri > sofdec > SFH_AnlyMaxPlyLenAud_f2.c */
/* CRI Sofdec movies: the audio length in a movie header.
   From a matched decomp.me scratch (decomp.me/scratch/sOUZH). */
#define TRUE	(1)

typedef int Sint32;
typedef Sint32 Bool;

typedef struct {
    Sint32 status;
    void* header_data;
    Sint32 data_size;
    Sint32 sfm_version;
} SfhObj;

/* Reads the maximum play length of the audio. 0 when the header is not one this version reads. */
// src: DECOMPME sOUZH.c SFH_AnlyMaxPlyLenAud
Bool SFH_AnlyMaxPlyLenAud(SfhObj* sfh, Sint32* max_ply_len_aud) {
    Bool is_ok;
    void* data = sfh->header_data + 0xB0;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        *max_ply_len_aud = *(Sint32*)(data + 0x8);
        return TRUE;
    }
    return is_ok;
}

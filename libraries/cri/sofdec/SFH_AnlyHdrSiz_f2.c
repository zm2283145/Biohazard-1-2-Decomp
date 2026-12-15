// cc: ee-gcc2.96 -O2 -g2
/* FILE 2 ONLY | libraries > cri > sofdec > SFH_AnlyHdrSiz_f2.c */
/* CRI Sofdec movies: the header size in a movie header.
   From a matched decomp.me scratch (decomp.me/scratch/krcqq). */
#define TRUE	(1)

typedef int Sint32;
typedef Sint32 Bool;

typedef struct {
    Sint32 status;
    void* header_data;
    Sint32 data_size;
    Sint32 sfm_version;
} SfhObj;

/* Reads the header's size. 0 when the header is not one this version reads. */
// src: DECOMPME krcqq.c SFH_AnlyHdrSiz
Bool SFH_AnlyHdrSiz(SfhObj* sfh, Sint32* hdr_size) {
    Bool is_ok;
    Sint32* data = sfh->header_data + 0x80;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        *hdr_size = *data;
        return TRUE;
    }
    return is_ok;
}

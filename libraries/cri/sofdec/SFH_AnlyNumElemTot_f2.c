// cc: ee-gcc2.96 -O2 -g2
/* FILE 2 ONLY | libraries > cri > sofdec > SFH_AnlyNumElemTot_f2.c */
/* CRI Sofdec movies: the stream count in a movie header.
   From a matched decomp.me scratch (decomp.me/scratch/SJliq). */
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

/* Reads how many streams the movie has in all. 0 when the header is not one this version reads. */
// src: DECOMPME SJliq.c SFH_AnlyNumElemTot
Bool SFH_AnlyNumElemTot(SfhObj* sfh, Sint32* num_elem_tot) {
    Bool is_ok;
    void* data = sfh->header_data + 0xB0;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        *num_elem_tot = *(Uint8*)(data);
        return TRUE;
    }
    return is_ok;
}

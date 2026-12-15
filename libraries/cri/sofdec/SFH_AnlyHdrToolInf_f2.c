// cc: ee-gcc2.96 -O2 -g2
/* FILE 2 ONLY | libraries > cri > sofdec > SFH_AnlyHdrToolInf_f2.c */
/* CRI Sofdec movies: the tool information in a movie header.
   From a matched decomp.me scratch (decomp.me/scratch/2M24x). */
#define TRUE	(1)

typedef int Sint32;
typedef Sint32 Bool;

typedef struct {
    Sint32 status;
    void* header_data;
    Sint32 data_size;
    Sint32 sfm_version;
} SfhObj;

typedef struct {
    char buffer[0x20];
} SfhToolInfo;

/* Copies the text of the tool that made the movie, with an ending zero byte. 0 when there is no valid header. */
// src: DECOMPME 2M24x.c SFH_AnlyHdrToolInf
Bool SFH_AnlyHdrToolInf(SfhObj* sfh, SfhToolInfo* tool_inf) {
    Bool is_ok;
    SfhToolInfo* data = sfh->header_data + 0x60;
    is_ok = isEffectiveObj(sfh);
    if (is_ok) {
        is_ok = TRUE;
        memset(tool_inf, 0, sizeof(SfhToolInfo) + 1);
        *tool_inf = *data;
    }
    return is_ok;
}

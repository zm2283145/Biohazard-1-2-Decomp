// cc: ee-gcc2.96 -O2 -g2
/* FILE 2 ONLY | libraries > cri > sofdec > SFH_AnlyHdrToolVer_f2.c */
/* CRI Sofdec movies: the tool version in a movie header.
   From a matched decomp.me scratch (decomp.me/scratch/iu8hx). */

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

/* Reads the version of the tool that made the movie from its text. 0 when there is none. */
// src: DECOMPME iu8hx.c SFH_AnlyHdrToolVer
Bool SFH_AnlyHdrToolVer(SfhObj* sfh, Sint32* major_version, Sint32* minor_version) {
    SfhToolInfo tool_inf;
    char pad[0x10]; /* match: the original's frame is 0x10 bytes larger than tool_inf needs */
    Bool is_ok;

    is_ok = SFH_AnlyHdrToolInf(sfh, &tool_inf);
    if (is_ok) {
        is_ok = getToolVer(&tool_inf, major_version, minor_version) != 0;
    }
    return is_ok;
}

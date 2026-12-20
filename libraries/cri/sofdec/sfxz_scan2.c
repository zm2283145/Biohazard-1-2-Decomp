// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfxz_scan2.c */
/* CRI SFX, depth part (SFXZ): a frame's range of depths.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxz.c. */
#include "cri/sfx_ob.h" /* Outbreak's layout */
#include "cri/stdio_2.h"
#include "cri/sj.h"

void sfxzmv_GetZfrmInf(SfxZHn *zhn, char *tag, char *endtag, char **data, int *size);

extern char D_002230D0[];
extern char D_002230E0[];
extern char D_002230E8[];
extern char D_002230F0[];
extern char D_002230F8[];

/* Reads the nearest and farthest depth of a frame from the stream's tags: ZMFSIZE gives the length of one entry,
   ZMFDATA holds the entries as hexadecimal text. Without the first tag the range is everything. */
// src: DW4 src/cri/sfxz.c SFXZ_GetZfrmRange
void SFXZ_GetZfrmRange(SfxZHn *zhn, int frame, int *first, int *second) {
    char *p;
    int len;
    int n;
    int x;
    int y;
    int z;
    char *str;
    sfxzmv_GetZfrmInf(zhn, D_002230E0 /* "ZMFSIZE" */, D_002230D0 /* "SFXINFE" */, &p, &len);
    if (p == 0) {
        *first = 0;
        *second = 0x7FFFFFFF;
        return;
    }
    sscanf(p, D_002230E8 /* "%x" */, &n);
    sfxzmv_GetZfrmInf(zhn, D_002230F0 /* "ZMFDATA" */, D_002230D0 /* "SFXINFE" */, &p, &len);
    str = p;
    if (str == 0) {
        *first = 0x7FFFFFFF; /* @bug: *second is left unset. */
        return;
    }
    sscanf(str + n * frame, D_002230F8 /* "%x %x %x" */, &x, &y, &z);
    *first = y;
    *second = z;
}

#ifdef NON_MATCHING /* 27 of 32 instructions differ with ee-gcc 2.96 (no other ee-gcc here is closer): the game's
                       copy was built by a later tool chain, which puts the first store in the branch-likely's delay
                       slot and pads the failure path with a nop; DW4 notes the same */
/* The entry between tag and endtag in the depth frames' tag group, or none and size 0 when there is no group. */
// src: DW4 src/cri/sfxz.c sfxzmv_GetZfrmInf (given there as C in a comment)
void sfxzmv_GetZfrmInf(SfxZHn *zhn, char *tag, char *endtag, char **data, int *size) {
    SfxChunk *vfrm = &zhn->vfrm;
    SfdSjChunk in;
    SfdSjChunk out;

    if (vfrm->valid != 1 || vfrm->data == 0) {
        *data = 0;
        *size = 0;
        return;
    }
    in.data = vfrm->data;
    in.len = vfrm->size;
    SJ_SearchTag(&in, tag, endtag, &out);
    *data = out.data;
    *size = out.len;
}
#endif

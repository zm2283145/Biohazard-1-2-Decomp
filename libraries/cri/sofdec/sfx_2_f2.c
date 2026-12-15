// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfx_2_f2.c */
/* CRI Sofdec effects: the interlaced mark of a frame.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c. */
#define SFX_GetTypeInterlace func_0017D388
#include "cri/sfx_ob.h" /* Outbreak's layout */

int SUD_AnalyTypeInterlace(char *data, int size);

/* Whether the user data of the handle's movie marks the frame as interlaced. */
// src: DW4 src/cri/sfx.c SFX_GetExtFlag
int SFX_GetTypeInterlace(SfxHn *hn) {
    /* match: a pointer to the pair, so that both words are read from its address */
    int *sud = hn->sud;
    return SUD_AnalyTypeInterlace((char *)sud[0], sud[1]);
}

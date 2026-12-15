// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_IsEndcode.c */
/* CRI ADX player: recognising the end of an ADX file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"

/* Whether the data starts with an ADX footer (0x8001); *ftrlen is then all of len. */
// src: DW4 src/cri/adxt.c ADXT_IsEndcode
int ADXT_IsEndcode(unsigned char *buf, int len, int *ftrlen) {
    unsigned short word;

    if (len < 2) {
        return 0;
    }
    word = *(unsigned short *)buf;
    if ((unsigned short)((word >> 8) | (word << 8)) != 0x8001) {
        return 0;
    }
    *ftrlen = len;
    return 1;
}

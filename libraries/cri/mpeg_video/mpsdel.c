// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpsdel.c */
/* Written from Outbreak's code; the start code kinds are those of dw4/cri/mps.h. */

#include "cri/mps.h"

/* Classifies the start code 00 00 01 xx at p as one of the MPS_SC_* kinds, 0 when it is none of them. */
int MPSDEL_CheckDelim(unsigned char *p) {
    unsigned int code;

    code = p[0];
    code <<= 8;
    code |= p[1];
    code <<= 8;
    code |= p[2];
    code <<= 8;
    code |= p[3];
    switch (code) {
    case 0x1BA:
        return MPS_SC_PACK;
    case 0x1BB:
        return MPS_SC_SYSHDR;
    case 0x1B9:
        return MPS_SC_END;
    case 0x1BD:
    case 0x1BE:
    case 0x1BF:
        return MPS_SC_PES;
    }
    return (code - 0x1C0 < 0x30) << 18;
}

// cc: mwcps2-3.0b52-030722 -O3 -str readonly -DTARGET_PS2 -DDEBUG
/* FILE 2 ONLY | engine > text > knjsub_f2.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/sf33rd/Source/PS2/mc/knjsub.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define kata1 D_0021C510
#define kata2 D_0021C520
#include "capcom/knjsub.h"

extern u8 kata1[9];

extern u8 kata2[56];

/* Returns the Shift JIS code that Sony's font has for an ASCII or half-width katakana character. */
// src: SF3 src/anniversary/sf33rd/Source/PS2/mc/knjsub.c ascii2sjis_sce
u32 ascii2sjis_sce(u8 data) {
    /* control characters and space give a full-width space */
    if (data < 0x21) {
        return 0x8140;
    }

    /* printable ASCII */
    if (data < 0x7F) {
        return data + 0x7FFF + 0x6D7F;
    }

    if (data < 0xA1) {
        return 0x8140;
    }

    if (data < 0xA6) {
        return kata1[data - 0xA1] + 0x7FFF + 0x6E01;
    }

    if (data == 0xB0) {
        return 0xEEBA;
    }

    if (data == 0xDE) {
        return 0xEEAA;
    }

    if (data == 0xDF) {
        return 0xEEA9;
    }

    return kata2[data - 0xA6] + 0x7FFF + 0x6F01;
}

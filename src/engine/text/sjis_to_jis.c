/* BOTH GAMES | engine > text > sjis_to_jis.c */
/* Converts a Shift JIS character code to its JIS X 0208 code, which gives the character's glyph number in the font
   files. font.c calls it. From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/font.c. */
#include "capcom/common_9.h"
#include "capcom/font.h"
#pragma optimization_level 4
#pragma rodata on
#pragma rodata off

/*
 * Shift JIS to JIS X 0208: the first byte (0x81-0x9F, 0xE0-0xEF) gives the row pair, the
 * trail byte (0x40-0x7E, 0x80-0x9E, 0x9F-0xFC) the column and the odd/even row.
 * The second lead-byte case, the second trail-byte case and the sum are done in 64 bits
 * (daddiu, then dsll32/dsra32): `lead` is the first byte as a long, computed by the same
 * expression as jisHigh (MWCC shares the andi, so lead needs no masking or extension).
 */
/* Converts a Shift JIS code (the first byte gives the row pair, the second the column) to a JIS X 0208 code.
   Both games. */
// src: MH2 0x002E7B80
s32 Font_SjisToJis(u32 sjis) {
    s32 jisHigh = (sjis >> 8) & 0xFF;
    MWCC_LONG lead = (sjis >> 8) & 0xFF;
    u32 jisLow = sjis & 0xFF;
    MWCC_LONG trail;

    if (jisHigh >= 129 && jisHigh < 160) {
        jisHigh -= 129;
    } else if (jisHigh >= 224 && jisHigh < 240) {
        jisHigh = lead - 193;
    }
    trail = jisLow;
    jisHigh <<= 1;
    if (trail >= 64 && trail < 127) {
        jisLow -= 64;
    } else if (trail >= 128 && trail < 159) {
        jisLow = trail - 65;
    } else if (trail >= 159 && trail < 253) {
        jisLow -= 159;
        jisHigh++;
    }
    return (((MWCC_LONG)(u32)jisHigh + 1) << 8) + (MWCC_LONG)jisLow + 8225;
}

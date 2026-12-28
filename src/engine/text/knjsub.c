// cc: mwcps2-3.0b52-030722 -O3 -str readonly -DTARGET_PS2 -DDEBUG
/* BOTH GAMES | engine > text > knjsub.c */
/* Character code conversion for drawing text, used by both games: sjis2jis_nec turns a Shift JIS code into the JIS
   code of the NEC arrangement, and ascii2sjis_sce turns an ASCII or half-width katakana character into the Shift
   JIS code that Sony's font has. font.c calls both. From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp,
   used with the author's permission): src/anniversary/sf33rd/Source/PS2/mc/knjsub.c. These functions compile to
   the same bytes as Outbreak's. Their names stay as the donor has them; a #define maps the table names to the ones
   the assembly uses. */
#define kata1 D_00216C40
#define kata2 D_00216C50
#include "capcom/knjsub.h"
#include "knjsub_work.h"

#ifdef VERSION_F2
u8 D_00216C40[9] = {
    0xA1, 0xD4, 0xD5, 0xA0, 0xA4, 0, 0, 0, 0,
};

u8 D_00216C50[56] = {
    0xF0, 0x9F, 0xA1, 0xA3, 0xA5, 0xA7, 0xE1, 0xE3, 0xE5, 0xC1, 0, 0xA0, 0xA2, 0xA4, 0xA6, 0xA8, 0xA9, 0xAB, 0xAD,
    0xAF, 0xB1, 0xB3, 0xB5, 0xB7, 0xB9, 0xBB, 0xBD, 0xBF, 0xC2, 0xC4, 0xC6, 0xC8, 0xC9, 0xCA, 0xCB, 0xCC, 0xCD, 0xD0,
    0xD3, 0xD6, 0xD9, 0xDC, 0xDD, 0xDE, 0xDF, 0xE0, 0xE2, 0xE4, 0xE6, 0xE7, 0xE8, 0xE9, 0xEA, 0xEB, 0xED, 0xF1,
};
#endif

#ifndef VERSION_F2
u8 D_00216C40[9] = {
    0xA1, 0xD4, 0xD5, 0xA0, 0xA4, 0, 0, 0, 0,
};

u8 D_00216C50[56] = {
    0xF0, 0x9F, 0xA1, 0xA3, 0xA5, 0xA7, 0xE1, 0xE3, 0xE5, 0xC1, 0, 0xA0, 0xA2, 0xA4, 0xA6, 0xA8, 0xA9, 0xAB, 0xAD,
    0xAF, 0xB1, 0xB3, 0xB5, 0xB7, 0xB9, 0xBB, 0xBD, 0xBF, 0xC2, 0xC4, 0xC6, 0xC8, 0xC9, 0xCA, 0xCB, 0xCC, 0xCD, 0xD0,
    0xD3, 0xD6, 0xD9, 0xDC, 0xDD, 0xDE, 0xDF, 0xE0, 0xE2, 0xE4, 0xE6, 0xE7, 0xE8, 0xE9, 0xEA, 0xEB, 0xED, 0xF1,
};
#endif

/* Converts a Shift JIS code to a JIS X 0208 code in the NEC arrangement.
   Both games. */
// src: SF3 src/anniversary/sf33rd/Source/PS2/mc/knjsub.c sjis2jis_nec
u32 sjis2jis_nec(u32 code) {
    u16 hib;
    u16 lob;

    u32 var_s2;

    hib = (code >> 8) & 0xFF;
    lob = code & 0xFF;

    if (hib < 0xA0) {
        var_s2 = 0x71;
    } else {
        var_s2 = 0xB1;
    }

    hib -= var_s2;
    hib = hib * 2 + 1;

    if (lob > 0x7F) {
        lob -= 1;
    }

    if (lob >= 0x9E) {
        lob -= 0x7D;
        hib += 1;
    } else {
        lob -= 0x1F;
    }

    return (hib << 8) | lob;
}




/* Returns the Shift JIS code that Sony's font has for an ASCII or half-width katakana character.
   Both games. */
// src: SF3 src/anniversary/sf33rd/Source/PS2/mc/knjsub.c ascii2sjis_sce
u32 ascii2sjis_sce(u8 data) {
    // Maps control characters and space to full-width space
    if (data < 0x21) {
        return 0x8140;
    }

    // Maps printable ASCII chars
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


s32 utf82unicode(const u8** str);

u32 unicode2index(_kanji_w* kw, u32 code);


u32* get_uni_adrs2(_kanji_w* kw, u32 code);

s32 is_unicode_han(_kanji_w* kw, u32 index);


s32 KnjStrLen(const s8* str);

s32 KnjCheckCode(const s8* str);

u32* make_env_pkt(u32* p, u32  , u32  );

u32* make_img_pkt(u32* p, u32* img, u32 dbp, u32 dbw, u32 dbsm, u32 dsax, u32 dsay, u32 rrw, u32 rrh);



u32* make_fbg_pkt(_kanji_w* kw, u32* p, u32*  , u32 han_f);

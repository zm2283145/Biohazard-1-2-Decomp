// cc: mwcps2-3.0b52-030722 -O3 -str readonly -DTARGET_PS2 -DDEBUG
/* BOTH GAMES | engine > text > utf8_to_unicode.c */
/* Reads UTF-8 text for drawing: utf82unicode takes one character (one to three bytes) from the text and returns
   its code, or -1 when the bytes are not valid (a first byte of 0x80 to 0xBF or 0xF0 and above, or a missing or
   wrong follow-on byte). font.c and the text width code call it for fonts that use UTF-8. From Street Fighter III
   3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/sf33rd/Source/PS2/mc/knjsub.c. It compiles to the same bytes as Outbreak's. */
#include "capcom/knjsub.h"
#include "knjsub_work.h"

/* Reads one UTF-8 character (one to three bytes) from the text, moves the pointer past it and returns its code, or -1
   when the bytes are not valid.
   Both games. */
// src: SF3 src/anniversary/sf33rd/Source/PS2/mc/knjsub.c utf82unicode
s32 utf82unicode(const u8** str) {
    s32 code;
    s32 tmpa;
    s32 tmpb;

    code = **str;
    *str += 1;

#ifdef VERSION_F1_US_200
    if (code > 0xBF) {
#else
    if (code > 0x7F) { /* 0x80 to 0xBF is not a first byte: it falls through to the -1 below */
#endif
        if ((code >= 0xC0) && (code < 0xE0)) {
            tmpa = **str;

            if (tmpa == 0) {
                return -1;
            }

            *str += 1;

            if (tmpa < 0x80 || tmpa > 0xBF) {
                return -1;
            }

            code = ((code & 0x1F) << 6) | (tmpa & 0x3F);
        } else if ((code >= 0xE0) && (code < 0xF0)) {
            tmpa = **str;

            if (tmpa == 0) {
                return -1;
            }

            *str += 1;

            if (tmpa < 0x80 || tmpa > 0xBF) {
                return -1;
            }

            tmpb = **str;

            if (tmpb == 0) {
                return -1;
            }

            *str += 1;

            if (tmpb < 0x80 || tmpb > 0xBF) {
                return -1;
            }

            code = (tmpb & 0x3F) | (((code & 0xF) << 12) | ((tmpa & 0x3F) << 6));
        } else {
            return -1;
        }
    }

    return code;
}

u32 unicode2index(_kanji_w* kw, u32 code);


u32* get_uni_adrs2(_kanji_w* kw, u32 code);

s32 is_unicode_han(_kanji_w* kw, u32 index);


s32 KnjStrLen(const s8* str);

s32 KnjCheckCode(const s8* str);

u32* make_env_pkt(u32* p, u32  , u32  );

u32* make_img_pkt(u32* p, u32* img, u32 dbp, u32 dbw, u32 dbsm, u32 dsax, u32 dsay, u32 rrw, u32 rrh);



u32* make_fbg_pkt(_kanji_w* kw, u32* p, u32*  , u32 han_f);

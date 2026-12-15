/* BOTH GAMES | libraries > access > ask kana kanji > imeq.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the characters' JIS and Shift JIS codes.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imeq.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#include "capcom/types_4.h"

/* the same code as MH1's ask_jis2sjis */
#define ask_jis2sjis row_cell_to_two_byte_code

int is_jis();
int setmean();
int srch_ucode();
int ask_jis2sjis();

/* Sets the top four bits of n display codes at p to kind, the way they are drawn. */
// src: MH1 0x00247440
void change_kind(u16 *p, int n, int kind) {
    u16 k;

    k = (kind & 0xFFFF) << 12;
    while (n-- != 0) {
        *p = (*p & 0xFFF) | k;
        p++;
    }
}

/* Returns the length of code x: 1 for 0x80xx, 0x85xx and 0x8600 to 0x869D, else 2. */
// src: MH1 0x00247490
int shiftlen(int x) {
    int c;
    int h;

    c = x & 0xFFFF;
    h = c & 0xFF00;
    switch (h) {
    case 0x8000:
    case 0x8500:
        return 1;
    case 0x8600:
        if ((c & 0xFF) < 0x9E) {
            return 1;
        }
    default:
        return 2;
    }
}

/* Turns the Shift JIS text s into display codes of the given kind at out; returns how many. */
// src: MH1 0x002474F0
int sstrtom(u16 *out, u8 *s, int kind) {
    u16 *p;
    int c;

    p = out;
    while (*s != 0) {
        c = *s;
        if (c < 0x80 || (c >= 0xA0 && c < 0xE0)) {
            p += setmean(p, *s++, kind);
        } else {
            p += setmean(p, ((c << 8) | s[1]) & 0xFFFF, kind);
            s += 2;
        }
    }
    return p - out;
}

/* Returns the one-byte reading code of a JIS character: the low byte of a digit or letter, the low byte with bit 7
   set of a hiragana, 0 for ASCII and katakana; srch_ucode looks up the rest. */
// src: MH1 0x002475D0
int to_ucode(int x) {
    int c;

    c = x & 0xFFFF;
    if (c > 0x20 && c < 0x7F) {
        return 0;
    }
    switch (c & 0xFF00) {
    case 0x2300:
        return c & 0x7F;
    case 0x2400:
        return ((c & 0x7F) | 0x80) & 0xFF;
    case 0x2500:
        return 0;
    default:
        return srch_ucode(x);
    }
}

/* True for a full-width katakana and, when flag is set, for the long vowel mark. */
/* match: an old-style definition; with a prototype, is_jiskig cuts the code to 16 bits again before the call. */
// src: MH1 0x00247660
int is_kata(c, flag)
u16 c;
int flag;
{
    if (flag != 0 && c == 0x213C) {
        return 1;
    }
    if ((c & 0xFF00) == 0x2500) {
        return 1;
    }
    return 0;
}

/* True for a JIS code from 0x3020 on, the kanji. */
// src: MH1 0x002476B0
int is_jisknj(int c) {
    return (c & 0xFFFF) >= 0x3020;
}

/* True for a JIS code before the kanji that is not katakana. */
// src: MH1 0x002476C0
int is_jiskig(int x) {
    int c;

    c = x & 0xFFFF;
    if (c >= 0x2120 && c < 0x3020) {
        return is_kata(x, 0) ? 0 : 1;
    }
    return 0;
}

/* Turns the display buffer (16-bit codes: the low nibble of the high byte is 0 for a one-byte character, odd for the
   first half of a two-byte one) into n bytes of Shift JIS at dst; returns the length. */
/* @bug: a code whose nibble is even and not 0 is never skipped, so the loop does not end. */
// src: MH1 0x00247710
int meantosjis(u16 *src, u8 *dst, int n) {
    u16 v;
    int cnt;
    int hi;
    u16 c2;
    u8 *d;
    u16 c;
    int t;

    cnt = 0;
    d = dst;
    while (cnt < n) {
        c = *src;
        hi = (c >> 8) & 0xF;
        if (hi == 0) {
            d[0] = c;
            src++;
            d++;
            cnt++;
        } else if (hi & 1) {
            src++;
            c2 = *src;
            t = (c << 8) & 0xFFFF;
            cnt++;
            if (((c2 >> 8) & 0xF) == hi + 1) {
                src++;
                cnt++;
                v = (t | (c2 & 0xFF)) & 0xFFFF;
                if (is_jis(v) != 0) {
                    v = ask_jis2sjis(v) & 0xFFFF;
                }
                d[0] = v >> 8;
                d[1] = v;
                d += 2;
            }
        }
    }
    *d = 0;
    return d - dst;
}

/* Shift JIS to JIS X 0208: row byte first, cell byte second; 0 for a code outside the table. */
/* match: c is u16 (the cell byte is cut off it, the result reuses it). */
// src: MH1 0x00247830
int ask_sjis2jis(u16 c) {
    int hi;

    hi = ((c & 0xFFFF) >> 8) & 0xFF;
    c &= 0xFF;
    if (c < 0x40 || c >= 0xFD || c == 0x7F) {
        return 0;
    }
    if ((hi & 0xFF) >= 0xE0) {
        hi = (hi - 0x40) & 0xFF;
    }
    hi = (((hi & 0xFF) - 0x81) * 2 + 0x21) & 0xFF;
    if (c >= 0x9F) {
        hi = (hi + 1) & 0xFF;
        c -= 0x7E;
        c &= 0xFF;
    } else {
        if (c >= 0x80) {
            c = (c - 0x20) & 0xFF;
        } else {
            c = (c - 0x1F) & 0xFF;
        }
    }
    return (((hi & 0xFF) << 8) | (c & 0xFF)) & 0xFFFF;
}

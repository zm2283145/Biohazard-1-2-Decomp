/* BOTH GAMES | libraries > access > ask kana kanji > imep.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the text a candidate shows, and tests of character
   codes.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imep.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#include "capcom/types_4.h"

typedef struct KH KH;
typedef struct PW PW;

struct KH {
    u8 flag;        /* 0x00 bit0 = continued, 0x80 = none */
    u8 str[5];      /* 0x01 */
    u8 x06;
    u8 x07;
    PW *pw;         /* 0x08 */
    u16 x0C;
    u16 x0E;
    KH *next;       /* 0x10 */
};

int jiritu_makedisp(KH *k, u16 *buf);
int sstrtom();
int roman_makedisp();

/* Writes n to out as three characters with spaces in front: how many candidates are left. Less than 0 shows as 0. */
// src: MH1 0x00246DA0
void kouho_set_num(int n, u8 *out) {
    int h;
    int t;

    if (n < 0) {
        n = 0;
    }
    h = n / 100;
    if (h != 0) {
        *out++ = h + 0x30;
    } else {
        *out++ = 0x20;
    }
    n = n % 100;
    t = n / 10;
    if (t != 0 || out[-1] != 0x20) {
        *out++ = t + 0x30;
    } else {
        *out++ = 0x20;
    }
    n = n % 10;
    *out = n + 0x30;
}

/* Puts in buf what the clause of len characters at pos shows with candidate k: the candidate's word and the typed
   kana after it, or the kana alone when k has no word. Returns the length. */
// src: MH1 0x00246E90
int kouho_makedisp(int pos, int len, KH *k, u16 *buf) {
    int n;

    if (k == 0 || (k->flag & 0x80)) {
        return roman_makedisp(pos, len, buf, 0);
    } else {
        n = jiritu_makedisp(k, buf);
        buf += n;
        n += roman_makedisp(pos + k->x06, len - k->x06, buf, 0);
        return n;
    }
}

/* Puts the word of candidate k in buf from all its nodes and returns the length. */
// src: MH1 0x00246F50
int jiritu_makedisp(KH *k, u16 *buf) {
    int n;

    n = 0;
    for (;;) {
        n += sstrtom(buf + n, k->str, 6);
        if (!(k->flag & 1)) {
            break;
        }
        k = k->next;
    }
    return n;
}

/* True when c is a two-byte JIS code: both bytes from 0x21 to 0x7E. */
// src: MH1 0x00247200
int is_jis(u16 c) {
    int hi;
    int lo;
    int a;
    int b;
    int r;

    hi = c >> 8;
    lo = c & 0xFF;
    a = 0;
    r = 0;
    if ((hi & 0xFF) >= 0x21 && (hi & 0xFF) < 0x7F) {
        a = 1;
    }
    if (a != 0) {
        b = 0;
        if ((lo & 0xFF) >= 0x21 && (lo & 0xFF) < 0x7F) {
            b = 1;
        }
        if (b != 0) {
            r = 1;
        }
    }
    return r;
}

/* True when c is the first byte of a two-byte Shift JIS character. */
// src: MH1 0x00247270
int is_kanji(int c) {
    c = c & 0xFF;
    if (c < 0x81 || c >= 0xFD || (c >= 0xA0 && c < 0xE0)) {
        return 0;
    }
    return 1;
}

/* True when c is a two-byte Shift JIS code. */
// src: MH1 0x002472B0
int is_shift(int c) {
    u8 lo;

    lo = c;
    if (is_kanji((c & 0xFFFF) >> 8 & 0xFF) == 0) {
        return 0;
    }
    if (lo < 0x40 || lo >= 0xFD || lo == 0x7F) {
        return 0;
    }
    return 1;
}

/* BOTH GAMES | libraries > access > ask kana kanji > imev.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): looking up typed letters in the romaji tables.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imev.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#include "capcom/types_4.h"

extern u8 rmspec[39];
extern u8 D_005E6C91[];
extern u8 *D_005E6EA0[];

/* Returns the character c in upper case. */
// src: MH1 0x00248E90
int ToUpper(int c) {
    int u;

    u = c & 0xFF;
    if (u >= 0x61 && u < 0x7B) {
        return (u - 0x20) & 0xFF;
    }
    return c;
}

/* Looks up the letters from a to b in the list of special spellings (each a length, the letters and their text up to a
   0 byte). Returns the text, or 0 when they are not there. */
// src: MH1 0x00248EC0
u8 *getrda2(u16 *a, u16 *b) {
    u8 *p;
    int n;
    u16 *q;
    int k;
    int len;

    n = b - a;
    p = rmspec;
    while (*p != 0) {
        len = *p;
        p++;
        if (n == len) {
            q = a;
            k = n;
            while (k > 0) {
                if (*p != (ToUpper(*(u8 *)q++) & 0xFF)) {
                    break;
                }
                k--;
                p++;
            }
            if (k == 0) {
                return p;
            }
            p += k;
        } else {
            p += len;
        }
        while (*p++ != 0) {
        }
    }
    return 0;
}

/* Looks up the text of a one- or two-letter input in a table with one list of 11-byte entries per first letter (A-Z,
   any case): an entry is the second letter, then its 10 bytes of result. Returns the result, or 0 when there is none.
   An empty input gives a fixed default (D_005E6C91). */
u8 *func_005A3EC0(u16 *a, u16 *b) {
    int n = b - a;
    int k;
    u8 *p;
    u8 *end;
    int second;

    if (n == 0) {
        return D_005E6C91;
    }
    if (n == 1 || n == 2) {
        k = *(u8 *)a;
        if (k >= 'a' && k < '{') {
            k -= 'a';
        } else if (k >= 'A' && k < '[') {
            k -= 'A';
        } else {
            return 0;
        }
        p = D_005E6EA0[k];
        if (n == 1) {
            return p + 1;
        }
        do {
            k++;
            end = D_005E6EA0[k];
        } while (end == 0);
        second = ToUpper(((u8 *)a)[2]) & 0xFF;
        for (p += 0xB; p < end; p += 0xB) {
            if (*p == second) {
                return p + 1;
            }
        }
    }
    return 0;
}

/* BOTH GAMES | libraries > access > ask kana kanji > imeu.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the priority of a clause's candidates, and the kinds
   of ASCII characters.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imeu.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#include "capcom/types_4.h"

typedef unsigned long long u64;
typedef struct BS BS;

typedef struct PW {
    s16 x00;
    u8 x02;         /* word class */
    u8 x03;
    s32 x04;
    u64 id;         /* 0x08 dictionary word id */
} PW;

/* a clause that can start at a character */
struct BS {
    s16 len;        /* 0x00 */
    u8 x02;
    u8 x03;
    PW *pw;         /* 0x04 */
    u16 x08;        /* its points (bs_point) */
    s16 x0A;        /* points for following the clause before it (bs_ctd) */
    BS *next;       /* 0x0C */
};

extern u8 rmtype[256];      /* the kinds of each character */

/* Returns the priority of a candidate of clause b: the clause's points, or v and 1000 more when v is not 0. */
// src: MH1 0x00248A80
u16 kh_priority(BS *b, int v) {
    v = v & 0xFFFF;
    if (v != 0) {
        return (v + 0x3E8) & 0xFFFF;
    }
    return b->x08;
}

/* True for a digit or a letter. */
// src: MH1 0x00248AB0
int is_alphanum(int c) {
    return rmtype[c & 0xFF] & 0xC0;
}

/* True for a digit. */
// src: MH1 0x00248AD0
int is_num(int c) {
    return rmtype[c & 0xFF] & 0x80;
}

/* True for a letter. */
// src: MH1 0x00248AF0
int is_alpha(int c) {
    return rmtype[c & 0xFF] & 0x40;
}

/* True for a bracket. */
// src: MH1 0x00248B10
int is_paren(int c) {
    return rmtype[c & 0xFF] & 0x20;
}

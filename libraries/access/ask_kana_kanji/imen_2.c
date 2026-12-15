/* BOTH GAMES | libraries > access > ask kana kanji > imen_2.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the length of a clause.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imen.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#include "capcom/types_4.h"

#define im_state D_0023C0F0
#define kana_len D_0023C194

typedef struct BS BS;
typedef struct KH KH;

/* 0x1C-byte typed character / clause record, hchar[80] */
typedef struct HCHAR {
    s32 x00;
    void *ch;       /* 0x04 words found here */
    BS *bs;         /* 0x08 clauses that can start here */
    KH *kh;         /* 0x0C candidate list */
    s32 x10;
    s8 x14;
    s8 x15;         /* clause length */
    s8 x16;
    s8 x17;
    s8 x18;
    s8 x19;
    s8 x1A;
    s8 x1B;
} HCHAR;

extern HCHAR hchar[80];
extern int im_state;
extern int kana_len;

/* Returns the length of the clause at pos; 0 past the typed text, and 0 in input state 2 when x14 is not set. */
// src: MH1 0x00245650
int bunsetu_len(int pos) {
    HCHAR *h;

    if (pos >= kana_len) {
        return 0;
    }
    h = &hchar[pos];
    if (im_state == 2 && h->x14 == 0) {
        return 0;
    }
    return h->x15;
}

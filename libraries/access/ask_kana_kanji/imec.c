/* BOTH GAMES | libraries > access > ask kana kanji > imec.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): learning the words the player chose.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imec.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#include "capcom/types_4.h"

#define cur_pos D_0023C124
#define sel_job D_0023C118
#define func_mode D_0023C1B0
#define im_state D_0023C0F0
#define top_kh D_0023C178
#define gun_nkh D_0023C170

typedef unsigned long long u64;
typedef struct BS BS;
typedef struct KH KH;

typedef struct PW {
    s16 x00;
    u8 x02;
    u8 x03;
    s32 x04;
    u64 id;         /* 0x08 dictionary word id */
} PW;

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

/* word record handed to the dictionary (learning) */
typedef struct WD {
    u8 *yomi;       /* 0x00 */
    s16 len;        /* 0x04 */
    s8 x06;
    u8 x07;
    u8 x08;
    u8 *tango;      /* 0x0C */
} WD;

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
extern int cur_pos, func_mode, gun_nkh, sel_job, im_state;
extern KH *top_kh;
extern u8 prev_yomi[80];
extern u8 prev_tango[80];

int bunsetu_len();
int dic_tmptouroku();
int strlen();
void clear_prevwd();
void kh_learn();
void add_prevwd();
KH *take_kouho();

/* Records the word collected by add_prevwd in the temporary dictionary, with the class of kh's word (0x28 when kh has
   none). Does nothing when no word is being collected. */
// src: MH1 0x0023EB50
void prev_learn(KH *kh) {
    WD wd;
    PW *pw;

    if (prev_yomi[0] != 0) {
        wd.yomi = prev_yomi;
        wd.len = strlen(prev_yomi);
        wd.x06 = 0;
        if (kh == 0 || (pw = kh->pw) == 0) {
            wd.x08 = 0;
            wd.x07 = 0x28;
        } else {
            wd.x07 = pw->x02;
            wd.x08 = pw->x03;
        }
        wd.tango = prev_tango;
        dic_tmptouroku(&wd);
    }
}

/* Learns the chosen candidate of every clause from pos up to end. Clauses whose length changed from the first one
   (x16) are also joined: the first starts a new collected word, the next unchanged one completes and records it. */
void wd_learn(int pos, int end) {
    HCHAR *h;
    KH *kh;
    int len;

    while (pos < end && (len = bunsetu_len(pos)) != 0) {
        h = &hchar[pos];
        if (pos == cur_pos && (sel_job == 1 || func_mode >= 3)) {
            kh = take_kouho(top_kh, gun_nkh);
        } else {
            kh = take_kouho(h->kh, 0);
        }
        /* match: the goto keeps one copy of the first block; nested conditions that fall out to it give shorter code */
        if (im_state != 3 && func_mode < 3) {
learn:
            kh_learn(pos, len, kh, h->bs);
            pos += len;
        } else if (h->x16 != 0 && (s8)(s32)h->x16 != h->x15) {   /* match: the casts extend x16 a second time */
            add_prevwd(pos, len, kh, 1);
            kh_learn(pos, len, kh, h->bs);
            pos += len;
        } else if (prev_yomi[0] == 0) {
            goto learn;
        } else {
            add_prevwd(pos, len, kh, 0);
            prev_learn(kh);
            clear_prevwd();
            pos += len;
        }
    }
}

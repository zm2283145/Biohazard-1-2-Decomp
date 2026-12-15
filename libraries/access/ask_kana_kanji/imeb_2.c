/* BOTH GAMES | libraries > access > ask kana kanji > imeb_2.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the display of the clauses.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imeb.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#define cur_pos D_0023C124
#define cur_len D_0023C120
#define func_mode D_0023C1B0
#define gun_nkh D_0023C170
#define sel_job D_0023C118
#define top_kh D_0023C178

#include "capcom/g_alias.h"
#include "capcom/types_4.h"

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

extern struct KH {
    u8 flag;
    u8 str[5];
    u8 x06;
    u8 x07;
    PW *pw;
    u16 x0C;
    u16 x0E;
    KH *next;
};

extern struct BS {
    s16 len;
    u8 x02;
    u8 x03;
    PW *pw;
    u16 x08;
    s16 x0A;
    BS *next;
};

typedef struct HCHAR {
    s32 x00;
    void *ch;       /* 0x04 chmem list */
    BS *bs;         /* 0x08 bsmem list */
    KH *kh;         /* 0x0C candidate list */
    s32 x10;
    s8 x14;
    s8 x15;         /* bunsetu length */
    s8 x16;
    s8 x17;
    s8 x18;
    s8 x19;
    s8 x1A;
    s8 x1B;
} HCHAR;

extern HCHAR hchar[80];

extern int cur_len, cur_pos, func_mode, gun_nkh, sel_job;
extern KH *top_kh;
extern u16 meanbuf[152];
extern u8 outbuf[152];
int bunsetu_len();
void change_kind();
int current_makedisp();
int first_makedisp();
int kouho_makedisp();
int meantosjis();
KH *take_kouho();

/* Draws the conversion's clauses into the display buffer: the chosen clause (cur_pos) in the selected style, the
   others in the plain one; returns the number of characters. */
// src: MH1 0x0023E630
int disp_select(void) {
    u16 *p;
    int k;
    int total;
    int pos;
    int len;

    total = 0;
    pos = 0;
    p = meanbuf;
    while ((len = bunsetu_len(pos)) != 0) {
        if (pos == cur_pos) {
            k = current_makedisp(pos, len, p);
            cur_len = len;
            change_kind(p, k, 7);
        } else {
            k = first_makedisp(pos, len, p);
            change_kind(p, k, 6);
        }
        pos += len;
        p += k;
        total += k;
    }
    return total;
}

/* Draws the chosen candidate of the clause at pos into buf; returns the number of characters. */
// src: MH1 0x0023E720
int current_makedisp(pos, len, buf)
int pos;
int len;
u16 *buf; {
    KH *kh;

    if (sel_job == 1 || func_mode >= 3) {
        kh = take_kouho(top_kh, gun_nkh);
    } else {
        kh = take_kouho(hchar[pos].kh, 0);
    }
    return kouho_makedisp(pos, len, kh, buf);
}

int first_makedisp();

/* The n characters of the conversion from arg0 on as a Shift-JIS string, in outbuf. */
// src: MH1 0x0023E920
u8 *select_subtostr(int arg0, int n) {
    int k;
    int pos;
    u16 *p;
    int len;
    int end;

    p = meanbuf;
    pos = arg0;
    end = arg0 + n;
    while (pos < end && (len = bunsetu_len(pos)) != 0) {
        if (pos == cur_pos) {
            k = current_makedisp(pos, len, p);
        } else {
            k = first_makedisp(pos, len, p);
        }
        p += k;
        pos += len;
    }
    meantosjis(meanbuf, outbuf, p - meanbuf);
    return outbuf;
}

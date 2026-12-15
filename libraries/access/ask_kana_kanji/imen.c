/* BOTH GAMES | libraries > access > ask kana kanji > imen.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the clauses that can start at a character.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imen.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#include "capcom/types_4.h"

typedef unsigned long long u64;
typedef struct BS BS;
typedef struct KH KH;
typedef struct CH CH;
typedef struct PWM PWM;

typedef struct PW {
    s16 x00;
    u8 x02;
    u8 x03;
    s32 x04;
    u64 id;         /* 0x08 dictionary word id */
} PW;

struct CH {
    s16 len;        /* 0x00 */
    u8 x02;
    u8 x03;
    s32 x04;
    u64 id;         /* 0x08 */
    u16 x10;
    u16 x12;
    CH *next;       /* 0x14 */
};

struct PWM {
    s16 len;        /* 0x00 */
    u8 x02;
    u8 x03;
    u8 x04;
    u8 x05;
    PWM *next;      /* 0x08 */
};

/* a clause that can start at a character */
struct BS {
    s16 len;        /* 0x00 */
    u8 x02;
    u8 x03;
    PW *pw;         /* 0x04 */
    u16 x08;
    s16 x0A;
    BS *next;       /* 0x0C */
};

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
extern u8 kana_ustr[39];

void free_mem();
BS *alloc_bsmem();
PWM *pword_list();
int not_bhead();
void free_pwmemlist();
int setu_end();

/* Makes the clauses word ch can start at pos: ch with each run of particles and endings pword_list finds after it,
   and ch alone when its class can end a clause and the next character can begin one. Returns the first, or -1 when
   pword_list does. */
// src: MH1 0x00245340
BS *make_bsmem(int pos, int end, CH *ch) {
    int p;
    s16 clen;
    PWM *l;
    PWM *list;
    BS *first;
    BS *prev;
    BS *b;

    first = 0;
    clen = ch->len;
    prev = 0;
    p = pos + clen;
    l = pword_list(p, end, ch->x02, ch->x03);
    if (l == (PWM *)-1) {
        return (BS *)-1;
    }
    list = l;
    while (l != 0) {
        b = alloc_bsmem();
        if (b == 0) {
            break;
        }
        if (first == 0) {
            first = b;
        }
        b->len = clen + l->len;
        b->x02 = l->x04;
        b->x03 = l->x05;
        b->pw = (PW *)ch;
        b->x08 = 0;
        b->x0A = 0;
        b->next = 0;
        if (prev != 0) {
            prev->next = b;
        }
        l = l->next;
        prev = b;
    }
    free_pwmemlist(list);
    if (clen > 0 && setu_end(ch->x02, ch->x03) != 0) {
        if (p >= end || not_bhead(kana_ustr[p]) == 0) {
            b = alloc_bsmem();
            if (b != 0) {
                if (first == 0) {
                    first = b;
                }
                b->len = clen;
                b->x02 = ch->x02;
                b->x03 = ch->x03;
                b->pw = (PW *)ch;
                b->x08 = 0;
                b->x0A = 0;
                b->next = 0;
                if (prev != 0) {
                    prev->next = b;
                }
            }
        }
    }
    return first;
}

/* Frees the clauses at pos that are not len characters long. */
// src: MH1 0x002455C0
void unify_bsmem(int pos, int len) {
    BS **pp;
    BS *b;

    pp = &hchar[pos].bs;
    b = *pp;
    while (b != 0) {
        if (b->len == len) {
            pp = &b->next;
        } else {
            *pp = b->next;
            free_mem(b);
        }
        b = *pp;
    }
}

/* Keeps the first length of the clause at pos in x16, so a later change of it can be learned. */
// src: MH1 0x002456C0
void save_fst_bslen(int pos) {
    HCHAR *h;

    h = &hchar[pos];
    if (h->x16 == 0 && h->x14 != 0) {
        h->x16 = h->x15;
    }
}

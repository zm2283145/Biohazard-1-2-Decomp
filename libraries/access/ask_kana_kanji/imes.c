/* BOTH GAMES | libraries > access > ask kana kanji > imes.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the points a clause gets for the one before it.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imes.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#include "capcom/types_4.h"

#define syn_match adjust_rank_midrange_class_pairs
#define josi_match adjust_transition_rank_for_high_raw_code_classes_and_base_shape

typedef unsigned long long u64;
typedef struct BS BS;
typedef struct KH KH;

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

int ignore_syn();
int setu_point(BS *b, BS *n);
int ktu_match(int a, u8 c, int t, int pt);
int setu_match(int u, int t, u8 c, int pt, int kind);
int syn_match();
int josi_match();

/* Starts the points of the clauses at pos: 10 for a prefix (word class 0x19), else 0. */
// src: MH1 0x00248050
void bs_prefix(int pos) {
    BS *b;
    PW *pw;
    HCHAR *h;

    h = &hchar[pos];
    for (b = h->bs; b != 0; b = b->next) {
        b->x0A = 0;
        pw = b->pw;
        if (pw != 0 && pw->x02 == 0x19 && pw->x00 == 0) {
            b->x0A = 0xA;
        }
    }
}

/* Gives each clause that can follow clause b (at pos, before end) its points for standing after it. */
// src: MH1 0x002480C0
void bs_ctd(BS *b, int pos, int end) {
    BS *n;
    int point;
    int next;
    int len;

    len = b->len;
    if (b->x02 == 0xFF || (next = pos + len) >= end) {
        return;
    }
    n = hchar[next].bs;
    if (n == 0) {
        return;
    }
    while (n != 0) {
        n->x0A = 0;
        if (ignore_syn(n) == 0) {
            point = setu_point(b, n);
            if (point > 0) {
                n->x0A = point;
            }
        }
        n = n->next;
    }
}

/* True when the clause's word is of class 0x28 or 0x29, which the points leave out. */
// src: MH1 0x00248180
int ignore_syn(BS *b) {
    PW *pw;

    pw = b->pw;
    if (pw != 0 && (pw->x02 == 0x28 || pw->x02 == 0x29)) {
        return 1;
    }
    return 0;
}

/* The points clause b gets when clause n (or nothing) comes after it, from the classes and endings of their words.
   A following word of class 0x28 gives none. */
// src: MH1 main/ime/ime_nm.c setu_point
int setu_point(BS *b, BS *n) {
    int pt;
    int a;
    u8 c;
    int u;
    int t;
    int k;
    PW *p;

    pt = 0;
    c = u = 0;
    a = b->x02;
    if (a >= 0x2D && (u8)a < 0x39) {
        u = b->x03;
    } else {
        c = b->x03;
    }
    if (n == 0) {
        t = 0;
    } else if ((p = n->pw) == 0) {
        t = 0;
    } else {
        t = p->x02;
        if (t == 0x28) {
            return 0;
        }
        if ((u8)t == 0x29 || ((u8)t == 0x19 && p->x00 > 0) || ((u8)t == 0x1F && p->id == -1)) {
            pt += 0x14;
        }
    }
    p = b->pw;
    if (p != 0) {
        k = p->x02;
        if (k == 0x19 && p->x00 == 0) {
            pt += 0xA;
        } else if (k == 0x1B || k == 0x1C) {
            pt += 3;
        } else if (k == 0x1A) {
            pt += 2;
        } else if (k <= 0x19 || k >= 0x1F) {
            pt += 1;
        }
    }
    if ((u8)c != 0 || (u8)a == 0xD) {
        return ktu_match(a, c, t, pt);
    }
    if ((u8)a == 0x2D) {
        return setu_match(u, t, 0xFF, pt, 0);
    }
    if ((u8)t >= 0x32 && (u8)t < 0x39) {
        p = n->pw;
        if (p != 0) {
            u = p->x03;
        } else {
            u = 0;
        }
        return setu_match((u8)u, a, c, pt, 2);
    }
    if ((u8)a >= 0x14 && (u8)a < 0xC0) {
        return syn_match(a, t, pt, pt);
    }
    if ((u8)a >= 0xC0) {
        return josi_match(b, a);
    }
    return pt;
}

/* The rank of a clause that ends in a particle of class c (0xC1 to 0xFF) before a clause of class d: the points the pair
   earns over base. */
// src: MH1 main/ime/ime_nm.c josi_match
int josi_match(BS *b, int c, int d, int base) {
    PW *p;
    int t;
    int kind;
    int low;
    int cls;

    kind = 0;
    p = b->pw;
    if (p != 0) {
        t = p->x02;
        if ((t >= 0x14 && t <= 0x19) || t == 0x32) {
            kind++;
            if (p->x00 + 1 == b->len) {
                kind++;
            }
        }
    }
    cls = c & 0xFF;
    if (cls == 0xC7) {
        low = 0;
        if ((u8)d > 0 && (u8)d < 0xE) {
            low = 1;
        }
        if (low != 0) {
            return base + 0x1E;
        }
        return base + 0x19;
    } else if (cls == 0xC8) {
        if ((u8)d == 0) {
            return base;
        }
        if (kind == 2) {
            return base + 0x14;
        }
        return base + 5;
    } else if (cls == 0xC1 || cls == 0xE1) {
        return kind == 2 ? base + 5 : base;
    } else if ((u32)(cls - 0xC4) <= 1 || (cls >= 0xCE && cls < 0xD2)) {
        if (((u8)d > 0 && (u8)d <= 0xD) || ((u8)d >= 0x16 && (u8)d < 0x18)) {
            return base + 5;
        }
        return base;
    } else if (cls == 0xC2) {
        if ((u8)d == 0) {
            return base;
        }
        if (kind == 2) {
            base += 3;
        }
        return base;
    } else if (cls >= 0xFC && cls < 0xFE && (u8)d > 0 && (u8)d < 0x18) {
        return base + 0x12;
    } else if ((cls == 0xFA || cls == 0xFE) && (u8)d >= 0x14 && (u8)d < 0x19) {
        return base + 0x12;
    }
    return base;
}

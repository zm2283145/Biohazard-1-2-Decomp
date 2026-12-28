/* BOTH GAMES | libraries > access > ask kana kanji > imeo.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): making a clause's candidates and drawing their window.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imeo.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#include "capcom/types_4.h"

#define kouho_rest D_005E8248
#define kouho_head D_0023B7A8
#define top_kh D_0023C178
#define cur_pos D_0023C124
#define gun_nkh D_0023C170
#define func_mode D_0023C1B0
#define cur_len D_0023C120
#define gun_num D_0023C174
#define kwin_len D_0023C17C
#define lit_485_0036E088 D_005F81A8

typedef unsigned long long u64;
typedef struct BS BS;
typedef struct KH KH;
typedef struct CH CH;
typedef struct KL KL;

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

struct KL {
    BS *bs;         /* 0x00 */
    u16 pri;        /* 0x04 */
    KH *kh;         /* 0x08 */
    KL *next;       /* 0x0C */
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
extern int cur_len, cur_pos, func_mode, gun_nkh;
extern KH *top_kh;
extern u16 meanbuf[152];
extern u64 wdsbuf[128];
extern u8 kana_ustr[39];
extern int kwin_len, gun_num;
extern u8 kouho_head[5];
extern u8 kouho_rest[11];
extern u8 lit_485_0036E088[];

void change_kind();
int kouho_makedisp();
void free_khmemlist();
void free_mem();
KH *kh_followed(KH *k);
KH *kh_skip(KH *k);
int strlen();
int is_kanji();
KH *alloc_khmem();
int dic_get1num();
int dic_get1wd();
u16 kh_priority();
KH *null_kouho(int len);
KH *create_kouho(u8 *buf, PW *pw, int len, KH **out, KH **tail);
void all_kouho();
void disp_kouho();
int inc_gun();
int kstrncpy(u8 *dst, u8 *src, int n);
int kwin_length();
void kouho_set_num();
int sstrtom();
void trans_roman();

#ifndef VERSION_F2
u8 D_005E8248[11] = {
    0x20, 0x20, 0x8E, 0x63, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0,
};
#endif

#ifdef VERSION_F2
u32 D_005E6D58[2] = {
    0x638E2020U, 0x20202020U,
};
#endif

/* True for the characters that are punctuation. */
// src: MH1 0x00245C20
int is_kuten(int c) {
    c = c & 0xFF;
    if (c >= 0xA0) {
        return 0;
    }
    switch (c) {
    case 0x20:
    case 0x21:
    case 0x2C:
    case 0x2E:
    case 0x3A:
    case 0x3B:
    case 0x3F:
    case 0x98:
    case 0x9B:
    case 0x9C:
        return 1;
    default:
        return 0;
    }
}

/* Gives the clause of len characters at pos a first candidate when it has none: the most recently learned word of the
   clause with the highest priority, or the typed kana when there is no word. */
// src: MH1 0x00245CC0
void first_kouho(int pos, int len) {
    HCHAR *h;
    BS *b;
    BS *best;
    PW *pw;
    int pri;
    u16 p;
    KH *kh;
    KH *out;
    KH *tl;

    best = 0;
    pri = 0;
    h = &hchar[pos];
    if (h->kh == 0) {
        b = h->bs;
        if (b == (BS *)-1) {
none:
            h->kh = null_kouho(len);
        } else {
            while (b != 0) {
                if (b->len == len) {
                    if (b->pw == 0) {
                        p = 0;
                    } else {
                        /* match: without the mask one instruction is missing */
                        p = kh_priority(b, ((CH *)b->pw)->x10) & 0xFFFF;
                    }
                    if (p > (pri & 0xFFFF) || best == 0) {
                        pri = p;
                        best = b;
                    }
                }
                b = b->next;
            }
            if (best == 0) {
                goto none;
            }
            pw = best->pw;
            if (pw == 0 || pw->x00 == 0) {
                goto none;
            }
            if (pw->id == -1) {
                if (pw->x02 != 0x1F || dic_get1num(kana_ustr + pos, pw->x00, (u8 *)wdsbuf) <= 0) {
                    goto none;
                }
            } else if (dic_get1wd(pw->id, pw->x02, pw->x03, (u8 *)wdsbuf) <= 0) {
                goto none;
            }
            kh = create_kouho((u8 *)wdsbuf, pw, pw->x00, &out, &tl);
            h->kh = kh;
        }
    }
}

/* Puts the candidate list on the clause at cur_pos, starting at entry idx of its groups (the rest of an earlier
   group carries over to the next one); from the first group again when idx is past the last. With flag 1 it first
   makes all the candidates and, outside the function screens, draws them. */
// src: MH1 0x00245E70
void init_kouho(int idx, int flag) {
    KH *k;
    int n;

    if (flag == 1) {
        all_kouho();
    }
    k = hchar[cur_pos].kh;
    if (func_mode > 0) {
        kwin_len = 0x50;
    } else {
        kwin_len = kwin_length(cur_pos * 0x1C, cur_pos);
    }
    n = inc_gun(k);
    while (idx >= n) {
        idx -= n;
        while (n-- != 0) {
            k = kh_followed(k);
        }
        if ((n = inc_gun(k)) == 0) {
            init_kouho(0, 0);
            goto done;
        }
    }
    top_kh = k;
    gun_nkh = idx;
    gun_num = n;
done:
    if (flag == 1 && func_mode == 0) {
        disp_kouho();
    }
}

/* Frees the candidates of each entry of list l. */
/* @bug: only the first node of each candidate list is freed (free_khmemlist frees a whole one). */
// src: MH1 0x00246280
void free_kouholists(KL *l) {
    while (l != 0) {
        free_mem(l->kh);
        l = l->next;
    }
}

/* Makes the candidate that shows the len typed characters as they are. */
// src: MH1 0x002462D0
KH *null_kouho(int len) {
    KH *k;

    k = alloc_khmem();
    if (k != 0) {
        k->flag = 0x80;
        k->str[0] = 0;
        k->x06 = len;
        k->x07 = 0;
        k->pw = 0;
        k->x0C = 0xFFFF;
        k->next = 0;
    }
    return k;
}

/* Makes a candidate for the first len characters of a clause from the dictionary word at buf: its offset, learning
   counter and, from byte 5, its text. Text that does not fit the first node goes on in more nodes. Puts the first
   node in out and the last in tail; NULL when memory runs out. */
// src: MH1 0x00246320
KH *create_kouho(u8 *buf, PW *pw, int len, KH **out, KH **tail) {
    u8 *s;
    int n;
    int m;
    KH *k;
    KH *k2;

    s = buf + 5;
    n = strlen(s);
    if ((k = alloc_khmem()) == 0) {
        return 0;
    }
    k->flag = 0;
    m = kstrncpy(k->str, s, 4);
    k->x06 = len;
    n -= m;
    s += m;
    k->x07 = buf[4];
    k->pw = pw;
    k->x0C = *(u16 *)buf;
    k->x0E = *(u16 *)(buf + 2);
    k->next = 0;
    *out = k;
    while (n > 0) {
        if ((k2 = alloc_khmem()) == 0) {
            free_khmemlist(*out);
            return 0;
        }
        k->flag |= 1;
        k2->flag = 2;
        m = kstrncpy(k2->str, s, 0xE);   /* a node after the first holds text up to its next pointer */
        k2->next = 0;
        n -= m;
        k->next = k2;
        s += m;
        k = k2;
    }
    *tail = k;
    return *out;
}

/* Copies up to n bytes of text without cutting a two-byte character, ends it with a zero byte and returns how many
   bytes it copied. */
// src: MH1 0x00246460
int kstrncpy(u8 *dst, u8 *src, int n) {
    int total;
    int c;

    total = n;
    while ((c = *src) && n > 0) {
        if (is_kanji(c) != 0) {
            if (n <= 1) {
                break;
            }
            n--;
            *dst++ = *src++;
        }
        n--;
        *dst++ = *src++;
    }
    *dst = 0;
    return total - n;
}

/* Makes a candidate from the len characters typed at pos themselves, written the way mode says (trans_roman). */
// src: MH1 0x00246520
KH *raw_kouho(int pos, int len, int mode) {
    KH *out;
    KH *tail;
    u8 *w;

    w = (u8 *)wdsbuf;
    *(u16 *)w = 0xFFFF;
    ((u16 *)w)[1] = 0;
    w[4] = 0;
    trans_roman(w + 5, pos, len, mode);
    return create_kouho(w, 0, len, &out, &tail);
}

/* Takes the candidate with the highest priority off the lists and returns it; NULL when all are empty. */
// src: MH1 0x002466C0
KH *kh_merge_getone(KL *list) {
    int best;
    KH *r;
    KL *sel;
    KL *l;

    best = 0;
    sel = 0;
    for (l = list; l != 0; l = l->next) {
        if (l->kh != 0 && (sel == 0 || l->pri > (u16)best)) {
            best = l->pri;
            sel = l;
        }
    }
    if (sel == 0) {
        return 0;
    }
    r = sel->kh;
    sel->kh = kh_skip(r);
    sel->pri = (sel->kh == 0) ? 0 : kh_priority(sel->bs, sel->kh->x0E);
    return r;
}

/* Cuts candidate k off its list and returns the one after it. */
// src: MH1 0x00246A10
KH *kh_skip(KH *k) {
    KH *r;

    while (k->flag & 1) {
        k = k->next;
    }
    r = k->next;
    k->next = 0;
    return r;
}

/* Returns the candidate after k, past the nodes k's text goes on in. */
// src: MH1 0x00246A50
KH *kh_followed(KH *k) {
    while (k->flag & 1) {
        k = k->next;
    }
    return k->next;
}

/* Returns the last node of the list k. */
// src: MH1 0x00246A90
KH *kh_endof(KH *k) {
    KH *n;

    if (k == 0) {
        return 0;
    }
    for (;;) {
        n = k->next;
        if (n == 0) {
            break;
        }
        k = n;
    }
    return k;
}

/* Returns the number of candidates in the list k. */
// src: MH1 0x00246AD0
int kh_count(KH *k) {
    int n;

    n = 0;
    while (k != 0) {
        k = kh_followed(k);
        n++;
    }
    return n;
}

/* Returns the candidate n places after k. */
// src: MH1 0x00246BB0
KH *take_kouho(KH *k, int n) {
    while (n-- != 0) {
        k = kh_followed(k);
    }
    return k;
}

/* Draws the candidate window: the count of those left, then each candidate of the group with its number, the chosen
   one (gun_nkh) in the selected style; the rest of the window up to kwin_len is blanked. */
// src: MH1 0x00246C10
void disp_kouho() {
    int i;
    KH *k;
    int pos;
    int len;
    u16 *q;

    kouho_set_num(kh_count(top_kh) - gun_nkh - 1, kouho_rest + 5);
    sstrtom(meanbuf, kouho_rest, 0);
    pos = 0xA;
    k = top_kh;
    for (i = 0; i < gun_num; i++) {
        kouho_head[2] = i + 0x31;
        pos += sstrtom(meanbuf + pos, kouho_head, 0);
        q = meanbuf + pos;
        len = kouho_makedisp(cur_pos, cur_len, k, q);
        if (i == gun_nkh) {
            change_kind(q, len, 7);
        } else {
            change_kind(q, len, 0);
        }
        pos += len;
        if ((k = kh_followed(k)) == 0) {
            break;
        }
    }
    while (pos < kwin_len) {
        sstrtom(meanbuf + pos, lit_485_0036E088, 0);
        pos++;
    }
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

#ifdef VERSION_F2
/* The space ASK's imeo.c writes between candidates. (The six words before it are ch_check's switch table, which
   its C now makes.) */
u8 D_005F81A8[8] = " ";
#else
/* D_005F7FA0 and D_005F8190 are jump tables built from C. */
u8 D_005F81A8[8] = " ";
#endif

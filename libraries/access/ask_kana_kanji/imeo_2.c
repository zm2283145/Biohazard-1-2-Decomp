/* BOTH GAMES | libraries > access > ask kana kanji > imeo_2.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): which characters can begin a clause, and merging the
   candidates of a clause.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imeo.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#include "capcom/types_4.h"

#define cur_len D_0023C120
#define cur_pos D_0023C124
#define e_khstr D_0023C16C
#define henkan_mode D_0023C160

typedef unsigned long long u64;
typedef struct BS BS;
typedef struct KH KH;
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
extern int cur_len, cur_pos;
extern u16 meanbuf[152];
extern u8 outbuf[152];
extern u64 wdsbuf[128];
extern u8 kana_ustr[39];
extern int henkan_mode;
extern u8 *e_khstr;

int kouho_makedisp();
void free_khmemlist();
KH *kh_followed();
int meantosjis();
int strlen();
void strncpy();
int ask_strncmp();
KL *alloc_klmem();
void free_klmemlist();
int dic_getallnum();
int dic_getallwd();
u16 kh_priority();
KH *null_kouho();
KH *create_kouho();
KH *get_kouholist(BS *b);
void free_kouholists();
void kh_mergesort(int pos, KL *list);
KH *raw_kouho();
KH *kh_endof();
void kh_append_init(int pos, KH *k);
void kh_append(int pos, KH **head, KH **tail, KH *k);
KH *kh_merge_getone();
int exist_kouho(u8 *s, int n);

/* True for the characters that cannot begin a clause: the long vowel mark and, as the second byte of their EUC code,
   the small kana, wo and n. Conversion modes 1 and 2 let every character begin one. */
// src: MH1 0x00245B50
int not_bhead(int c) {
    if (henkan_mode == 1 || henkan_mode == 2) {
        return 0;
    }
    switch (c & 0xFF) {
    case 0x9D:
    case 0xA1:
    case 0xA3:
    case 0xA5:
    case 0xA7:
    case 0xA9:
    case 0xC3:
    case 0xE3:
    case 0xE5:
    case 0xE7:
    case 0xEE:
    case 0xF2:
    case 0xF3:
        return 1;
    }
    return 0;
}

/* Adds every candidate for the chosen clause to its list: the words of each way to read its cur_len characters, by
   priority. */
// src: MH1 0x00245FC0
void all_kouho(void) {
    KH *kh;
    KL *n;
    KL *head;
    KL *tail;
    HCHAR *h;
    BS *b;

    h = &hchar[cur_pos];
    b = h->bs;
    if (b != (BS *)-1) {
        head = 0;
        tail = 0;
        while (b != 0) {
            if (b->len == cur_len) {
                if ((n = alloc_klmem()) == 0) {
                    free_kouholists(head);
                    head = 0;
                    break;
                }
                kh = get_kouholist(b);
                n->kh = kh;
                n->bs = b;
                n->pri = (kh == 0) ? 0 : kh_priority(b, kh->x0E);
                n->next = 0;
                if (head == 0) {
                    tail = n;
                    head = n;
                } else {
                    tail->next = n;
                    tail = n;
                }
            }
            b = b->next;
        }
        kh_mergesort(cur_pos, head);
        free_klmemlist(head);
    }
}

/* Returns a candidate for each dictionary word of clause b's first word, or the typed kana alone when there is none;
   NULL when memory runs out. */
// src: MH1 0x002460E0
KH *get_kouholist(BS *b) {
    int cnt;
    KH *out;
    KH *tl;
    PW *pw;
    KH *last;
    u8 *p;
    KH *first;

    pw = b->pw;
    if (pw == 0 || pw->x00 == 0) {
none:
        return null_kouho(b->len);
    }
    if (pw->id == -1) {
        if (pw->x02 != 0x1F || dic_getallnum(kana_ustr + cur_pos, pw->x00, (u8 *)wdsbuf, &cnt) <= 0) {
            goto none;
        }
    } else if (dic_getallwd(pw->id, pw->x02, pw->x03, (u8 *)wdsbuf, &cnt) <= 0) {
        goto none;
    }
    last = 0;
    first = 0;
    p = (u8 *)wdsbuf;
    while (cnt > 0) {
        if (create_kouho(p, pw, pw->x00, &out, &tl) == 0) {
            free_khmemlist(first);
            return 0;
        }
        if (first == 0) {
            first = out;
            last = tl;
        } else {
            last->next = out;
            last = tl;
        }
        p += 5;
        while (*p++ != 0) {
        }
        if ((u32)p & 1) {
            p++;
        }
        cnt--;
    }
    return first;
}

/* Replaces the chosen clause's candidates with its typed characters, written the way mode says (trans_roman). */
// src: MH1 0x00246590
void khmem_raw(int mode) {
    HCHAR *h;

    h = &hchar[cur_pos];
    free_khmemlist(h->kh);
    h->kh = raw_kouho(cur_pos, cur_len, mode);
}

/* Adds the candidates of list to the clause at pos by priority, then the typed kana; texts it already shows are left
   out. */
// src: MH1 0x002465F0
void kh_mergesort(int pos, KL *list) {
    KH *head;
    KH *tail;
    KH *k;
    HCHAR *h;

    h = &hchar[pos];
    head = h->kh;
    tail = kh_endof(head);
    kh_append_init(pos, head);
    while ((k = kh_merge_getone(list)) != 0) {
        kh_append(pos, &head, &tail, k);
    }
    if ((k = null_kouho(cur_len)) != 0) {
        kh_append(pos, &head, &tail, k);
    }
    h->kh = head;
}

/* Starts the record of texts the clause at pos already shows, in wdsbuf: for each candidate from k on, a length byte
   and its text. */
// src: MH1 0x00246790
void kh_append_init(int pos, KH *k) {
    int n;

    e_khstr = (u8 *)wdsbuf;
    while (k != 0) {
        n = meantosjis(meanbuf, e_khstr + 1, kouho_makedisp(pos, cur_len, k, meanbuf));
        *e_khstr = n;
        e_khstr++;
        e_khstr += n;
        k = kh_followed(k);
    }
}

/* Puts candidate k at the end of the list from head to tail, or frees it when the list already shows its text. The
   text joins the record while wdsbuf has room. */
// src: MH1 0x00246840
void kh_append(int pos, KH **head, KH **tail, KH *k) {
    int n;

    n = meantosjis(meanbuf, outbuf, kouho_makedisp(pos, cur_len, k, meanbuf));
    if (exist_kouho(outbuf, n) != 0) {
        free_khmemlist(k);
        return;
    }
    if (e_khstr + n + 1 <= (u8 *)(wdsbuf + 128)) {
        *e_khstr = n;
        e_khstr++;
        strncpy(e_khstr, outbuf, n);
        e_khstr += n;
    }
    if (*head == 0) {
        *tail = k;
        *head = k;
    } else {
        (*tail)->next = k;
    }
    *tail = kh_endof(k);
}

/* True when the record of shown texts has the n bytes at s. */
// src: MH1 0x00246960
int exist_kouho(u8 *s, int n) {
    u8 *p;
    int len;

    for (p = (u8 *)wdsbuf; p < e_khstr;) {
        len = *p;
        p++;
        if (len == n && ask_strncmp(p, s, len) == 0) {
            return 1;
        }
        p += len;
    }
    return 0;
}

/* Returns the width candidate k takes in the window: its word and two columns for each typed character after it. */
// src: MH1 0x00246B20
int kh_length(KH *k) {
    int n;
    int len;

    if (k->flag == 0x80) {
        return cur_len * 2;
    }
    n = (cur_len - k->x06) * 2;
    while (k->flag & 1) {
        len = strlen(k->str);
        k = k->next;
        n += len;
    }
    return n + strlen(k->str);
}

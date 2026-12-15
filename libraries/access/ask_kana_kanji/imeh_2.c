/* BOTH GAMES | libraries > access > ask kana kanji > imeh_2.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): looking words up in the dictionary and learning the
   one chosen.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imeh.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#include "capcom/types_4.h"

#define dic_fd D_0023B798
#define gaku_mode D_0023C128
#define suji_mode D_0023C12C

typedef long long s64;
typedef unsigned long long u64;

typedef struct SYN {
    u8 x00;
    u8 x01;
    u8 x02;
    u8 x03;
    u16 x04;
} SYN;

/* an entry found by its reading, with its words' classes */
typedef struct SYNR {
    s16 x00;
    s16 x02;
    s16 x04;
    s16 x06;
    s64 id;         /* 0x08 */
    s16 x10;
    s16 x12;
    s16 x14;
    SYN syn[32];    /* 0x16 */
} SYNR;

/* where one search (main_getsyn, tmp_getsyn) found the entry */
typedef struct SRCH {
    s16 page;       /* 0x00 */
    s16 off;        /* 0x02 */
    s16 x04;
    s16 x06;
    s32 x08;
    u8 *ent;        /* 0x0C */
} SRCH;

#define ELEN(p) (((p)[0] + ((p)[1] << 8)) & 0xFFFF)

extern int dic_fd;
extern int gaku_mode, suji_mode;

void strncpy();
int main_getsyn();
int tmp_getsyn();
int set_entid_tab();
int set_synref();
u8 *next_wd();
int get_entid_tab();
u8 *load_page();
u8 *load_temp();
void get1wd();
void getallwd();
void clear_allrtime();
int get_maxtime();
void shift_temp();
void update_nowtmp();
void update_nowpage();
int update_entid_rtime();

/* Looks the reading key up in the dictionary's pages and its temporary pages. Puts the classes of the words found in r
   and a handle to the entry in r->id; 1 when found, 0 when not, -3 when no dictionary is open. */
// src: MH1 0x00240A60
int dic_getsyn(u8 *key, int len, SYNR *r) {
    int n;
    int m;
    int cnt;
    u64 id;
    u8 buf[0x50];
    SRCH a;
    SRCH b;

    if (dic_fd == -1) {
        return -3;
    }
    strncpy(buf, key, (s16)len);
    buf[(int)(s16)len] = 0;   /* match: without the int cast one instruction is missing */
    n = main_getsyn(buf, len, &a);
    m = tmp_getsyn(buf, len, &b);
    if (n == 0 && m == 0) {
        return 0;
    }
    r->x00 = len;
    r->x10 = len;
    r->x12 = 1;
    r->x14 = 0;
    cnt = 0;
    if (n == 1) {
        r->x14 = set_synref(a.ent, r->syn, 0, &cnt);
    }
    if (m == 1) {
        r->x14 = set_synref(b.ent, r->syn, r->x14, &cnt);
    }
    id = set_entid_tab(a.page, a.off, b.off, cnt);
    r->id = id;
    if (id == -1) {
        return 0;
    }
    return 1;
}

/* Copies to out the most recently learned word of class (a, b) of entry id; 1 when there is one, 0 when not, -3 when
   no dictionary is open. */
// src: MH1 0x00240D50
int dic_get1wd(s64 id, int a, int b, u8 *out) {
    int off;
    int tmp;
    int rtime;
    int best;
    int page;

    if (dic_fd == -1) {
        return -3;
    }
    page = get_entid_tab(id, &off, &tmp, &rtime);
    if (page == -1) {
        return 0;
    }
    best = -1;
    if (off != -1) {
        get1wd(load_page(page) + off, a & 0xFF, b & 0xFF, &best, out, 0);
    }
    if (tmp != -1) {
        get1wd(load_temp(tmp), a & 0xFF, b & 0xFF, &best, out, 0x8000);
    }
    if (best == -1) {
        return 0;
    }
    return 1;
}

/* Copies every word of class (a, b) of entry id to buf and their number to out; returns as dic_get1wd does. */
// src: MH1 0x00240FE0
int dic_getallwd(s64 id, int a, int b, u8 *buf, int *out) {
    int off;
    int tmp;
    int cnt;
    int pos;
    int page;

    if (dic_fd == -1) {
        return -3;
    }
    page = get_entid_tab(id, &off, &tmp, &cnt);
    if (page == -1) {
        return 0;
    }
    cnt = 0;
    pos = 0;
    if (off != -1) {
        getallwd(load_page(page) + off, a & 0xFF, b & 0xFF, &cnt, &pos, buf, 0);
    }
    if (tmp != -1) {
        getallwd(load_temp(tmp), a & 0xFF, b & 0xFF, &cnt, &pos, buf, 0x8000);
    }
    if ((*out = cnt) == 0) {   /* match: as two statements the registers differ */
        return 0;
    }
    return 1;
}

/* Makes the word at offset code of entry id the most recently learned of the n entries in list: its counter goes one
   above their highest, and all start again when that reaches 0xFF. Bit 0x8000 of code means the temporary pages. With
   id -1 the word is a number, and codes 0 to 3 are the style to write numbers in. Returns 3 when done or when learning
   is off. */
// src: MH1 0x00241390
int dic_learn(u64 id, int code, u64 *list, int n) {
    int off;
    int tmp;
    int rt;
    int page;
    int c;
    u8 *base;
    u8 *p;

    if (gaku_mode == 0) {
        return 3;
    }
    if (dic_fd == -1) {
        return -3;
    }
    if (id == -1) {
        c = code & 0xFFFF;
        if (c >= 0 && c < 4) {
            suji_mode = c;
            clear_allrtime(list, n);
            update_entid_rtime(list, n, 0);
            return 3;
        }
    }
    page = get_entid_tab(id, &off, &tmp, &rt);
    if (page == -1) {
        return 0;
    }
    c = code & 0xFFFF;
    code = c & 0x8000;
    if (code != 0) {
        if (tmp == -1) {
            return 0;
        }
        base = load_temp(tmp);
    } else {
        if (off == -1) {
            return 0;
        }
        base = load_page(page) + off;
    }
    rt = get_maxtime(list, n);
    p = base + (c & ~0x8000) + 1;
    if (*p != 0 && (*p & 0xFF) == rt) {   /* match: the mask keeps a second andi */
        if (code != 0) {
            shift_temp(tmp);
            update_nowtmp();
        }
        return 3;
    }
    if (++rt == 0xFF) {
        clear_allrtime(list, n);
        rt = 1;
    }
    *p = rt;
    if (code != 0) {
        shift_temp(tmp);
        update_nowtmp();
    } else {
        update_nowpage();
    }
    update_entid_rtime(list, n, rt);
    return 3;
}

/* Sets the learning counter of every word of entry p back to 0. */
void clear_rtime(u8 *p) {
    u8 *end = p + ELEN(p);
    u8 *w = p + p[2] + 3;

    while (w < end) {
        w[1] = 0;
        w += 2;
        if (*w < 0xC) {
            w++;
        }
        w = next_wd(w, end);
    }
}

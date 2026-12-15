/* BOTH GAMES | libraries > access > ask kana kanji > imei_2.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): deleting a word from the dictionary.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imei.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#include "capcom/types_4.h"

#define dic_fd D_0023B798
#define dic_rw D_0023B79C

/* word record handed to the dictionary (learning) */
typedef struct WD {
    u8 *yomi;       /* 0x00 */
    s16 len;        /* 0x04 */
    s8 x06;
    u8 x07;
    u8 x08;
    u8 *tango;      /* 0x0C */
} WD;

#define ELEN(p) (((p)[0] + ((p)[1] << 8)) & 0xFFFF)

extern int dic_rw, dic_fd;

void strncpy();
u8 *next_wd();
u8 *load_page();
void update_nowpage();
u8 *end_page();
void shiftpage();
void init_entid_tab();
int srch_page();
int ask_strncmp();
int delwd(u8 *p, WD *w);
void setkbuf();
int setkbuflen();

/* Deletes word w from the dictionary's pages: 3 when done, 0 when it is not there, -3 when no dictionary is open, -6
   when it was opened with mode 0x8000. An entry left without words goes too. */
// src: MH1 0x00241A80
int dic_delete(WD *w) {
    int c;
    int d;
    int r;
    s16 klen;
    u8 buf[0x50];
    u8 *e;
    u8 *end;
    int none;

    none = 1;
    if (dic_fd == -1) {
        return -3;
    }
    if (dic_rw == 0x8000) {
        return -6;
    }
    strncpy(buf, w->yomi, w->len);
    buf[w->len] = 0;
    e = load_page(srch_page(buf));
    end = end_page(e);
    while (e < end) {
        klen = e[2];
        c = ask_strncmp(e + 3, buf, klen);
        if (c == 0) {
            if ((s16)klen == w->len) {   /* match: the cast extends klen a second time */
                none = 0;
                break;
            }
        } else if (c > 0) {
            break;
        }
        e += ELEN(e);
    }
    if (none != 0) {
        return 0;
    }
    r = delwd(e, w);
    if (r == 0) {
        return 0;
    }
    if (r == -1) {
        d = ELEN(e);
        shiftpage(e + d, end + 2, -d);
    } else {
        shiftpage(e + ELEN(e) + r, end + 2, -r);
    }
    init_entid_tab();
    update_nowpage();
    return 3;
}

/* Takes word w out of entry p and returns the number of bytes it had: 0 when it is not there, -1 when it is the only
   word, which stays. */
/* match: the parameter itself walks the words; with ent as the parameter the code is one instruction shorter. */
int delwd(u8 *p, WD *w) {
    u8 buf[0x80];
    int len;
    int n;
    int cl;
    u8 *ent;
    u8 *end;
    u8 *q;
    u8 *start;
    int tot;

    setkbuf(w->tango, buf);
    len = setkbuflen(w->tango);
    ent = p;
    buf[len] = 0;
    tot = ELEN(ent);
    end = ent + tot;
    p = ent + ent[2] + 3;
    while ((start = p, p < end)) {   /* match: start set in a for header or the body gives longer or other code */
        p += 2;
        if (*p < 0xC) {
            p++;
        }
        q = p;
        p = next_wd(p, end);
        cl = p - q;
        if (*start == w->x07 && cl == len && ask_strncmp(q, buf, cl) == 0) {
            break;
        }
    }
    n = p - start;
    if (n > 0) {
        if (start == ent + ent[2] + 3 && p == end) {
            return -1;
        }
        shiftpage(p, end, -n);
        tot -= n;
        ent[0] = tot % 256;
        ent[1] = tot / 256;
    }
    return n;
}

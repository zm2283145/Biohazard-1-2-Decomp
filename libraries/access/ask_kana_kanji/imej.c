/* BOTH GAMES | libraries > access > ask kana kanji > imej.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): dictionary entries, their handles and learning
   counters, and the temporary pages.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imej.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#include "capcom/types_4.h"

#define dic_fd D_0023B798
#define temp_page D_0023C158
#define temp_end D_0023C150
#define temp_top D_0023C154

typedef long long s64;
typedef unsigned long long u64;
typedef struct NODE NODE;

/* word record handed to the dictionary (learning) */
typedef struct WD {
    u8 *yomi;       /* 0x00 */
    s16 len;        /* 0x04 */
    s8 x06;
    u8 x07;
    u8 x08;
    u8 *tango;      /* 0x0C */
} WD;

typedef struct ENTID {
    u8 cnt;         /* 0x00 */
    u8 rtime;       /* 0x01 */
    u16 a;          /* 0x02 */
    s16 b;          /* 0x04 */
    s16 c;          /* 0x06 */
} ENTID;

struct NODE {
    u8 *rec;        /* 0x00 */
    NODE *next;     /* 0x04 */
};

#define ELEN(p) (((p)[0] + ((p)[1] << 8)) & 0xFFFF)

extern int dic_fd;
extern ENTID entid_tab[128];
extern NODE *hash_tab[80];
extern u8 temp_pages[8][0x400];
extern u8 *temp_top, *temp_end;
extern int temp_page;
extern u8 mainindex[0x1000];

void strncpy();
int prefix(u8 *a, u8 *b, int n);
int free_entid_tab(u32 id);
int d_read();
int seek_dic();
void setkbuf();
int setkbuflen();
NODE *alloc_node();

/* Frees an entry handle and reports success. */
// src: MH1 0x00241FE0
int dic_freeentid(int id) {
    free_entid_tab(id);
    return 3;
}

/* Compares two readings of up to n bytes, with a end at a zero byte, as strncmp does. */
// src: MH1 0x002423A0
int ask_strncmp(u8 *a, u8 *b, int n) {
    int d;
    s8 c;

    while (n-- != 0) {
        c = *a;
        d = (u8)c - *b;
        if (d != 0) {
            return d;
        }
        if (c == 0) {
            return 0;
        }
        a++;
        b++;
    }
    return 0;
}

/* True when the reading key goes on after the part it shares with the first reading of the page after page. */
// src: MH1 0x00242A80
int page_fix(int page, u8 *key) {
    return key[prefix(mainindex + (page + 1) * 4, key, 4)] != 0;
}

/* Returns how many characters of key are needed to tell it from the first reading of page, 4 at most. */
// src: MH1 0x00242AD0
int calc_pulen(int page, u8 *key) {
    int n;

    n = prefix(mainindex + page * 4, key, 4);
    if (n >= 4) {
        return n;
    }
    if (key[n] == 0) {
        return n;
    }
    return n + 1;
}

/* Returns how many of the first n bytes a and b share. */
// src: MH1 0x00242B40
int prefix(u8 *a, u8 *b, int n) {
    int i;

    i = 0;
    while (i < n) {
        if (*a != *b || *a == 0) {
            break;
        }
        i++;
        a++;
        b++;
    }
    return i;
}

/* Gives the place of entry handle id: its offset in the dictionary page to b, in the temporary pages to c, and its
   learning counter to rt. Returns the page, -1 for a handle not in use. */
// src: MH1 0x00242FA0
int get_entid_tab(u64 id, int *b, int *c, int *rt) {
    ENTID *e;

    if (id >= 0x80) {
        return -1;
    }
    e = &entid_tab[id];
    if (e->cnt == 0) {
        return -1;
    }
    *b = e->b;
    *c = e->c;
    *rt = e->rtime;
    return e->a;
}

/* Returns the highest learning counter of the n entry handles in ids. */
// src: MH1 0x00243010
int get_maxtime(u64 *ids, int n) {
    int i;
    int m;
    int id;

    m = 0;
    for (i = 0; i < n; i++) {
        id = ids[i];
        if (id >= 0 && id < 0x80) {
            if (entid_tab[id].cnt > 0) {
                if (m < entid_tab[id].rtime) {
                    m = entid_tab[id].rtime;
                }
            }
        }
    }
    return m;
}

/* Sets the learning counter of the n entry handles in ids to rt. */
// src: MH1 0x00243080
int update_entid_rtime(u64 *ids, int n, int rt) {
    int i;
    int id;

    for (i = 0; i < n; i++) {
        id = ids[i];
        if (id >= 0 && id < 0x80) {
            if (entid_tab[id].cnt > 0) {
                entid_tab[id].rtime = rt;
            }
        }
    }
    return 0;
}

/* Drops one use of entry handle id; -1 when it is not in use. */
// src: MH1 0x002430E0
int free_entid_tab(u32 id) {
    ENTID *e;

    if (id >= 0x80) {
        return -1;
    }
    e = &entid_tab[(s64)(int)id];   /* match: with one cast or none the index is extended another way */
    if (e->cnt == 0) {
        return -1;
    }
    e->cnt--;
    return 0;
}

/* Makes the entry handles forget their place in temporary page pg. */
// src: MH1 0x00243140
void clear_entid_tmpall(int pg) {
    int i;

    for (i = 0; i < 128; i++) {
        if (pg == (s16)(entid_tab[i].c >> 12)) {
            entid_tab[i].c = -1;
        }
    }
}

/* Makes the entry handles forget the temporary record at offset v. */
// src: MH1 0x00243190
void clear_entid_tmp(int v) {
    int i;

    for (i = 0; i < 128; i++) {
        if (v == entid_tab[i].c) {
            entid_tab[i].c = -1;
        }
    }
}

/* Returns the list in hash_tab for a reading: one for each first byte from 0xA0 to 0xEF, list 0 for the rest. */
// src: MH1 0x00243400
int hashfunc(u8 *key) {
    if (key[0] >= 0xA0 && key[0] < 0xF0) {
        return key[0] - 0xA0;
    }
    return 0;
}

/* Looks for the temporary record of the reading key. Puts its node in found, or the node it would go before (NULL at
   the end of the list), and returns the link that points there. */
// src: MH1 0x002434F0
NODE **srch_node(u8 *key, int len, NODE **found) {
    NODE *n;
    NODE *prev;
    u8 *e;
    int c;
    int klen;
    int h;

    prev = 0;
    h = hashfunc(key);
    n = hash_tab[h];
    while (n != 0) {
        e = n->rec;
        klen = (s16)e[2];
        c = ask_strncmp(e + 3, key, klen);
        if (c == 0) {
            if ((s16)len == (s16)klen) {
                break;
            }
        } else if (c > 0) {
            break;
        }
        prev = n;
        n = n->next;
    }
    *found = n;
    if (prev == 0) {
        return &hash_tab[(u32)h];   /* match: without the cast one instruction is missing */
    }
    return &prev->next;
}

/* Returns the offset of temporary record p: the page in bits 12 and up, the place in the page below. */
// src: MH1 0x00243740
int tmpoffset(u8 *p) {
    int d;

    d = p - temp_pages[0];
    return ((d / 1024) << 12) | (d % 1024);
}

/* Returns the temporary record at an offset made by tmpoffset. */
// src: MH1 0x00243780
u8 *load_temp(int off) {
    return temp_pages[(s16)(off >> 12)] + (s16)(off & 0xFFF);
}

/* Reads the temporary dictionary's eight pages from the dictionary file and puts every record of them in the hash
   lists; -1 when the file cannot be read. temp_top and temp_end become the free end and the limit of the page being
   filled. */
// src: MH1 0x002437B0
int read_temp(void) {
    NODE *nd;
    NODE **link;
    NODE *n;
    u8 *p;
    int i;
    u8 *pg;
    s16 klen;
    u8 key[0x50];

    if (seek_dic(0x1400) == -1) {
        return -1;
    }
    if (d_read(dic_fd, temp_pages, 0x2000) != 0x2000) {
        return -1;
    }
    for (i = 0; i < 8; i++) {
        pg = temp_pages[i];
        p = pg;
        while (ELEN(p) != 0) {
            klen = p[2];
            if (klen != 0) {
                /* match: each cast of klen keeps a sign extension */
                strncpy(key, p + 3, (int)klen);
                key[(s16)klen] = 0;
                link = srch_node(key, (int)klen, &nd);
                n = alloc_node();
                n->rec = p;
                n->next = nd;
                *link = n;
            }
            p += ELEN(p);
        }
        if (temp_page == i) {
            temp_top = p;
            temp_end = pg + 0x400;
        }
    }
    return 0;
}

/* Returns the size of a temporary record for word w: header, reading, class and counter, and the text. */
// src: MH1 0x00243980
int newwdlen(WD *w) {
    int extra;

    if (w->x08 != 0 || w->x07 >= 0x2D) {
        extra = 3;
    } else {
        extra = 2;
    }
    return w->len + 3 + extra + setkbuflen(w->tango);
}

/* Returns the bytes word w adds to an entry that exists: newwdlen without the header and reading. */
// src: MH1 0x002439F0
int updwdlen(WD *w) {
    int extra;

    if (w->x08 != 0 || w->x07 >= 0x2D) {
        extra = 3;
    } else {
        extra = 2;
    }
    return extra + setkbuflen(w->tango);
}

/* Writes the entry of len bytes for word w at r, with learning counter rt. */
// src: MH1 (mh1-xbox src/main/ime/ime_nm.c)
void set_record(u8 *r, int len, WD *w, int rt) {
    r[0] = len % 256;
    r[1] = len / 256;
    r[2] = w->len;
    r += 3;
    strncpy(r, w->yomi, w->len);
    r += w->len;
    r[0] = w->x07;
    r[1] = rt;
    r += 2;
    if (w->x08 != 0 || w->x07 >= 0x2D) {
        *r++ = w->x08;
    }
    setkbuf(w->tango, r);
}

/* Adds word w, add bytes long, to the end of entry r, with learning counter rt. */
// src: MH1 0x00243B20
void upd_record(u8 *r, int add, WD *w, int rt) {
    int old;

    old = ELEN(r);
    add += old;
    r[0] = add % 256;
    r[1] = add / 256;
    r += old;
    r[0] = w->x07;
    r[1] = rt;
    r += 2;
    if (w->x08 != 0 || w->x07 >= 0x2D) {
        *r = w->x08;
        r++;
    }
    setkbuf(w->tango, r);
}

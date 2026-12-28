/* BOTH GAMES | libraries > access > ask kana kanji > imej_2.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the dictionary file: numbers, learning, page cache,
   entry handles and temporary pages.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imej.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#include "capcom/types_4.h"

#define dic_fd D_0023B798
#define dic_rw D_0023B79C
#define entry2code D_0023B7A0
#define entry2upd D_0023C130
#define freelist D_0023C15C
#define gaku_mode D_0023C128
#define mainlower D_0023C144
#define mainupper D_0023C148
#define old_suji D_0023C134
#define old_temp D_0023C13C
#define page_top D_0023C140
#define suji_mode D_0023C12C
#define temp_end D_0023C150
#define temp_page D_0023C158
#define temp_top D_0023C154
#define temp_updated D_0023C14C
#define num_chars D_005E7A28

typedef long long s64;
typedef unsigned long long u64;
typedef struct NODE NODE;
typedef struct PAGE PAGE;

/* word record handed to the dictionary (learning) */
typedef struct WD {
    u8 *yomi;       /* 0x00 */
    s16 len;        /* 0x04 */
    s8 x06;
    u8 x07;
    u8 x08;
    u8 *tango;      /* 0x0C */
} WD;

struct PAGE {
    s32 id;         /* 0x00 page number or -1 */
    s32 dirty;      /* 0x04 */
    PAGE *next;     /* 0x08 */
    u8 data[0x400]; /* 0x0C */
};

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

extern int dic_rw, dic_fd;
extern int gaku_mode, suji_mode;
extern PAGE page_tab[10];
extern PAGE *page_top;
extern ENTID entid_tab[128];
extern NODE node_tab[512];
extern NODE *hash_tab[80];
extern NODE *freelist;
extern u8 temp_pages[8][0x400];
extern u8 *temp_top, *temp_end;
extern int temp_page, old_temp, old_suji, entry2upd, mainlower, mainupper;
extern u8 temp_updated;
extern u8 header[0x400];
extern u8 mainindex[0x1000];
extern u8 mydicname[];
extern u8 *entry2code;
extern u8 *num_chars[3];

int strlen();
void strncpy();
void clear_allrtime();
int get_maxtime();
int update_entid_rtime();
int newwdlen();
void set_record();
void init_entid_tab(void);
int ask_strncmp();
int strcpy();
int FAskRom_Open();
int FAskRom_Close();
int FAskRom_Read();
int FAskRom_Write();
int FAskRom_Seek();
int seek_dic();
u8 *set_num();
void init_page_tab(void);
int write_temp(void);
int read_temp();
void reset_temp(void);
void init_node_tab(void);
void init_hash_tab(void);
void page_gc(void);
NODE **srch_node();
void clear_entid_tmp();
void clear_entid_tmpall();
int tmpoffset();
s32 isnum(u8 *s);
int tmp_touroku(u8 *key, WD *w, int rt);

u8 title[34] = {
    0x41, 0x53, 0x4B, 0x20, 0x43, 0x6F, 0x70, 0x79, 0x72, 0x69, 0x67, 0x68, 0x74, 0x20, 0x28, 0x43, 0x29, 0x20, 0x41,
    0x43, 0x43, 0x45, 0x53, 0x53, 0x20, 0x43, 0x4F, 0x2E, 0x2C, 0x4C, 0x54, 0x44, 0x2E, 0,
};

char D_005F8150[32] = "\202O\202P\202Q\202R\202S\202T\202U\202V\202W\202X";

char D_005F8170[32] = "\201Z\210\352\223\361\216O\216l\214\334\230Z\216\265\224\252\213\343";

/* Learns word w in the temporary dictionary with learning counter 1; classes 0x28 and 0x29 become 0x27. Returns 3, or
   -3 when no dictionary is open. */
// src: MH1 0x00241DF0
int dic_tmptouroku(WD *w) {
    u8 buf[0x50];

    if (gaku_mode == 0) {
        return 3;
    }
    if (dic_fd == -1) {
        return -3;
    }
    strncpy(buf, w->yomi, w->len);
    if (w->x07 == 0x28 || w->x07 == 0x29) {
        w->x07 = 0x27;
    }
    buf[w->len] = 0;
    tmp_touroku(buf, w, 1);
    return 3;
}

/* Learns word w in the temporary dictionary as the most recent one of the n entry handles in list; a reading of digits
   only gets the number class 0x1F. Returns 3, or -3 when no dictionary is open. */
// src: MH1 0x00241E90
int dic_newlearn(WD *w, u64 *list, int n) {
    u8 buf[0x50];
    int rt;

    if (gaku_mode == 0) {
        return 3;
    }
    if (dic_fd == -1) {
        return -3;
    }
    strncpy(buf, w->yomi, w->len);
    buf[w->len] = 0;
    if (isnum(buf) != 0) {
        w->x07 = 0x1F;
    }
    rt = get_maxtime(list, n);
    rt++;
    if (rt == 0xFF) {
        clear_allrtime(list, n);
        rt = 1;
    }
    tmp_touroku(buf, w, rt);
    update_entid_rtime(list, n, rt);
    return 3;
}

/* True when the text s holds only digits. */
s32 isnum(u8 *s) {
    u8 c;

    for (; (c = *s) != 0; s++) {
        if (c < 0x30 || c > 0x39) {
            return 0;
        }
    }
    return 1;
}

/* Returns whether learning is on. */
// src: MH1 0x00242000
int dic_getgaku(void) {
    return gaku_mode;
}

/* Writes the number in the len digits at s to out in the style last chosen, or in style 0 when that one cannot hold
   it. Returns 1, or -3 when no dictionary is open. */
// src: MH1 0x00242010
int dic_get1num(u8 *s, int len, u8 *out) {
    if (dic_fd == -1) {
        return -3;
    }
    if (set_num(s, len, out, suji_mode) == 0) {
        set_num(s, len, out, 0);
    }
    return 1;
}

/* Writes the number in the n digits at s to out as a dictionary word, with two-byte characters: digit by digit in
   style 0 or 1, with the signs for tens, hundreds, thousands and each four digits in styles 2 and 3 (13 digits at
   most). Returns the byte after the text, NULL when the number does not fit or nothing is written. */
/* match: an old-style definition; with a prototype the callers extend n to 16 bits themselves. */
u8 *set_num(s, n, out, kind)
u8 *s;
s16 n;
u8 *out;
int kind;
{
    u8 *p;
    u8 *q;
    int i;
    int r;
    int d;
    int idx;
    int k;
    int g;
    u8 **cp;

    if (kind >= 2 && n > 13) {
        return 0;
    }
    *(s16 *)out = kind;
    *(s16 *)(out + 2) = 0;
    out[4] = 0;
    p = out + 5;
    q = p;
    for (i = 0; i < n; i++) {
        d = s[i] - 0x30;
        if (kind < 2) {
            p[0] = num_chars[kind][d * 2];
            p[1] = num_chars[kind][d * 2 + 1];
            p += 2;
        } else {
            r = n - i - 1;
            g = r % 4;
            if (d != 0 && (kind != 2 || d != 1 || (u32)(g - 1) > 1)) {
                k = (d > 0 && d <= 3) ? kind - 1 : 1;
                cp = &num_chars[k];
                p[0] = (*cp)[d * 2];
                p[1] = (*cp)[d * 2 + 1];
                p += 2;
            }
            if (r != 0 && (g != 0 || q != p) && (g == 0 || d != 0)) {
                if (g == 0) {
                    idx = r / 4 + 6;
                } else if (g == 1) {
                    idx = (kind == 2) ? 4 : 0;
                } else {
                    idx = g + 3;
                }
                p[0] = num_chars[2][idx * 2];
                p[1] = num_chars[2][idx * 2 + 1];
                p += 2;
                if (g == 0) {
                    q = p;
                }
            }
        }
    }
    if (p == out + 5) {
        return 0;
    }
    *p = 0;
    return p + 1;
}

/* Writes the number in the len digits at s to out in every style, the last chosen one first, and the count to cnt.
   Returns 1, or -3 when no dictionary is open. */
// src: MH1 0x002422C0
int dic_getallnum(u8 *s, int len, u8 *out, int *cnt) {
    int k;
    u8 *r;

    if (dic_fd == -1) {
        return -3;
    }
    *cnt = 0;
    r = set_num(s, len, out, suji_mode);
    if (r != 0) {
        out = r;
        (*cnt)++;
    }
    for (k = 0; k < 4; k++) {
        if (k != suji_mode) {
            r = set_num(s, len, out, k);
            if (r != 0) {
                out = r;
                (*cnt)++;
            }
        }
    }
    return 1;
}

/* The dictionary's file functions: each passes its arguments on to the dictionary in memory. */
// src: MH1 0x00242420
int d_open(u8 *name, int mode) {
    return FAskRom_Open(name, mode);
}

// src: MH1 0x00242430
int d_read(int fd, void *buf, int size) {
    return FAskRom_Read(fd, buf, size);
}

// src: MH1 0x00242440
int d_write(int fd, void *buf, int size) {
    return FAskRom_Write(fd, buf, size);
}

// src: MH1 0x00242450
int d_close(int fd) {
    return FAskRom_Close(fd);
}

// src: MH1 0x00242460
int d_seek(int fd, int pos, int whence) {
    return FAskRom_Seek(fd, pos, whence);
}

/* Sets the name of the dictionary open_dic opens. */
// src: MH1 0x00242470
void set_dicname(u8 *name) {
    strcpy(mydicname, name);
}

/* Opens the dictionary; -1 when it cannot. */
// src: MH1 0x00242480
int open_dic(void) {
    int fd;

    fd = d_open(mydicname, dic_rw);
    if (fd == -1) {
        dic_fd = -1;
        return -1;
    }
    dic_fd = fd;
    return 0;
}

/* Closes the dictionary; -1 when that fails. */
// src: MH1 0x002424D0
int close_dic(void) {
    if (d_close(dic_fd) == -1) {
        dic_fd = -1;
        return -1;
    }
    dic_fd = -1;
    return 0;
}

/* Moves to byte pos of the dictionary, opening it again once when that fails; -1 when it still fails. */
/* match: an old-style definition; with a prototype write_page and read_page cut the offset to 32 bits. */
// src: MH1 0x00242510
int seek_dic(pos)
int pos;
{
    if (d_seek(dic_fd, pos, 0) == -1) {
        if (open_dic() != 0) {
            return -1;
        }
        if (d_seek(dic_fd, pos, 0) == -1) {
            return -1;
        }
    }
    return 0;
}

/* Empties the page cache and the entry handles. */
// src: MH1 0x002425A0
void init_page(void) {
    init_page_tab();
    init_entid_tab();
}

/* Reads the dictionary's header and takes from it the number of pages, the temporary page being filled and the number
   style; -1 when it cannot be read or does not start with the dictionary's title. */
// src: MH1 0x002425D0
int read_head(void) {
    u8 *h;

    if (seek_dic(0) == -1) {
        return -1;
    }
    if (d_read(dic_fd, header, 0x400) != 0x400) {
        return -1;
    }
    h = header;
    if (ask_strncmp(h, title, strlen(title)) != 0) {
        return -1;
    }
    mainlower = 0;
    mainupper = h[0x2E] + (h[0x2F] << 8);
    old_temp = temp_page = h[0x30] + (h[0x31] << 8);
    old_suji = suji_mode = h[0x34] + (h[0x35] << 8);
    entry2upd = 0;
    return 0;
}

/* Writes the dictionary's header when the temporary page, the number style or the short readings changed; -1 when it
   cannot. */
// src: MH1 (mh1-xbox src/main/ime/ime_nm.c)
int flush_head(void) {
    u8 *p;

    p = header + 0x30;
    if (temp_page == old_temp && suji_mode == old_suji && entry2upd == 0) {
        return 0;
    }
    p[0] = temp_page % 256;
    p[1] = temp_page / 256;
    p[2] = gaku_mode % 256;
    p[3] = gaku_mode / 256;
    p[4] = suji_mode % 256;
    p[5] = suji_mode / 256;
    if (seek_dic(0) == -1) {
        return -1;
    }
    if (d_write(dic_fd, header, 0x400) != 0x400) {
        return -1;
    }
    return 0;
}

/* Reads the index: the first four bytes of each page's first reading. */
// src: MH1 0x002427F0
int read_index(void) {
    if (seek_dic(0x400) == -1) {
        return -1;
    }
    if (d_read(dic_fd, mainindex, 0x1000) != 0x1000) {
        return -1;
    }
    return 0;
}

/* True when the table of short readings has no mark for the one or two characters of key, so the dictionary need not
   be searched; 0 for characters the table does not cover. */
// src: MH1 0x00242850
int chk_entry2(u8 *key, int len) {
    int b;
    int row;
    u8 *q;

    if (key[0] < 0xA1) {
        return 0;
    }
    row = key[0] - 0xA1;
    if ((s16)len == 1) {
        b = 0;
    } else {
        if (key[1] < 0xA1) {
            return 0;
        }
        b = key[1] - 0xA0;
    }
    q = &entry2code[(b >> 3) + row * 0xB];
    if ((1 << (b & 7)) & *q) {
        return 0;
    }
    return 1;
}

/* Marks the one or two characters of key in the table of short readings. */
// src: MH1 0x00242900
void set_entry2(u8 *key, int len) {
    int b;
    int row;
    u8 *q;

    if (key[0] >= 0xA1) {
        row = key[0] - 0xA1;
        if ((s16)len == 1) {
            b = 0;
        } else {
            if (key[1] < 0xA1) {
                return;
            }
            b = key[1] - 0xA0;
        }
        q = &entry2code[(b >> 3) + row * 0xB];
        *q |= 1 << (b & 7);
        entry2upd = 1;
    }
}

/* Returns the dictionary page a reading belongs on: a binary search of the index. */
// src: MH1 (mh1-xbox src/main/ime/ime_nm.c)
int srch_page(u8 *key) {
    int hi;
    int lo;
    int mid;
    int c;

    hi = mainupper;
    lo = mainlower;
    while (lo + 1 < hi) {
        mid = (hi + lo) / 2;
        c = ask_strncmp(key, mainindex + mid * 4, 4);
        if (c == 0) {
            return mid;
        }
        if (c > 0) {
            lo = mid;
        } else {
            hi = mid;
        }
    }
    if (ask_strncmp(key, mainindex + lo * 4, 4) < 0) {
        lo--;
    }
    return lo;
}

/* Empties the cache of ten dictionary pages and links them in order. */
// src: MH1 0x00242B90
void init_page_tab(void) {
    PAGE *p;

    page_top = page_tab;
    for (p = page_tab; p < page_tab + 9; p++) {
        p->id = -1;
        p->dirty = 0;
        p->next = p + 1;
    }
    p->id = -1;
    p->dirty = 0;
    p->next = 0;
}

/* Writes a cached page back to the dictionary; -1 when it cannot. */
/* match: the s64 casts here and in read_page give the 64-bit shift. */
// src: MH1 0x00242C90
int write_page(PAGE *p) {
    if (seek_dic(((s64)p->id << 10) + 0x3400) == -1) {
        return -1;
    }
    if (d_write(dic_fd, p->data, 0x400) != 0x400) {
        return -1;
    }
    return 0;
}

/* Reads a cached page from the dictionary; -1 when the place cannot be reached. A failed read is not reported. */
// src: MH1 0x00242D00
int read_page(PAGE *p) {
    if (seek_dic(((s64)p->id << 10) + 0x3400) == -1) {
        return -1;
    }
    d_read(dic_fd, p->data, 0x400);
    return 0;
}

/* Returns the data of dictionary page id and moves it to the front of the cache; a page not there yet replaces the
   one used longest ago, which is written back first when it changed. */
// src: MH1 0x00242D60
u8 *load_page(int id) {
    PAGE *p;
    PAGE *prev;

    prev = 0;
    p = page_top;
    for (;;) {
        if (p->id == id) {
            if (prev != 0) {
                prev->next = p->next;
                p->next = page_top;
                page_top = p;
            }
            return p->data;
        }
        if (p->next == 0) {
            break;
        }
        prev = p;
        p = p->next;
    }
    prev->next = 0;
    p->next = page_top;
    page_top = p;
    if (p->dirty == 1) {
        write_page(p);
    }
    p->id = id;
    p->dirty = 0;
    read_page(p);
    return p->data;
}

/* Marks the page used last as changed. */
// src: MH1 0x00242E20
void update_nowpage(void) {
    page_top->dirty = 1;
}

/* Writes every changed page of the cache back to the dictionary; the pages keep their mark. */
// src: MH1 0x00242E30
void flush_pages(void) {
    PAGE *p;

    for (p = page_top; p != 0; p = p->next) {
        if (p->dirty == 1) {
            write_page(p);
        }
    }
}

/* Frees all 128 entry handles. */
void init_entid_tab(void) {
    s32 i;

    for (i = 127; i >= 0; i--) {
        entid_tab[i].cnt = 0;
    }
}

/* Returns a handle for the entry at offset b of page a and offset c of the temporary pages: the one it has, used once
   more, or a free one with learning counter rt; -1 when none is free. */
// src: MH1 0x00243400 (set_entid_tab)
int set_entid_tab(int a, int b, int c, int rt) {
    ENTID *e = entid_tab;
    int free = -1;
    int i;

    for (i = 0; i < 128; i++, e++) {
        if (e->cnt == 0) {
            if (free == -1) {
                free = i;
            }
        } else if (e->a == a && e->b == b && e->c == c) {
            e->cnt++;
            return i;
        }
    }
    if (free == -1) {
        return -1;
    }
    e = &entid_tab[free];
    e->cnt = 1;
    e->a = a;
    e->b = b;
    e->c = c;
    e->rtime = rt;
    return free;
}

/* Loads the temporary pages, or starts with empty ones when they cannot be read. */
// src: MH1 0x002431D0
void init_temp(void) {
    init_node_tab();
    init_hash_tab();
    if (read_temp() == -1) {
        reset_temp();
    }
    temp_updated = 0;
}

/* Writes the temporary pages back when they changed. */
// src: MH1 0x00243220
void flush_temp(void) {
    if (temp_updated != 0) {
        write_temp();
    }
}

/* Puts all 512 record nodes on the free list. */
// src: MH1 0x00243250
void init_node_tab(void) {
    NODE *n;

    for (n = node_tab; n < node_tab + 511; n++) {
        n->next = n + 1;
    }
    n->next = 0;
    freelist = node_tab;
}

/* Empties the 80 hash lists. */
void init_hash_tab(void) {
    s32 i;

    for (i = 79; i >= 0; i--) {
        hash_tab[i] = 0;
    }
}

/* Empties the eight temporary pages and starts filling the first. */
// src: MH1 0x00243360
void reset_temp(void) {
    int i;
    u8 *p;

    for (i = 0; i < 8; i++) {
        p = temp_pages[i];
        p[1] = 0;
        p[0] = 0;
    }
    temp_top = temp_pages[0];
    temp_end = temp_pages[1];
    temp_page = 0;
}

/* Takes a record node off the free list, emptying the oldest temporary page when none is left. */
// src: MH1 0x00243430
NODE *alloc_node(void) {
    NODE *n;

    if (freelist == 0) {
        page_gc();
    }
    n = freelist;
    freelist = n->next;
    return n;
}

/* Puts a record node back on the free list. */
// src: MH1 0x00243470
void free_node(NODE *n) {
    n->next = freelist;
    freelist = n;
}

/* Takes len bytes of the temporary page being filled, going on to the next page when they do not fit, and ends the
   page after them. */
// src: MH1 0x00243480
u8 *alloc_record(int len) {
    u8 *r;

    if (temp_top > temp_end - len - 2) {
        page_gc();
    }
    r = temp_top;
    temp_top += len;
    temp_top[0] = 0;
    temp_top[1] = 0;
    return r;
}

/* Ends the temporary page being filled and starts the next one, the oldest: its records leave the hash lists and the
   entry handles. */
// src: MH1 0x002435F0
void page_gc(void) {
    NODE *nd;
    NODE **link;
    u8 *p;
    s16 klen;
    u8 key[0x50];

    *temp_top = 0;
    temp_top++;
    *temp_top = 0;
    temp_page = (temp_page + 1) % 8;
    temp_top = temp_pages[temp_page];
    p = temp_top;
    temp_end = p + 0x400;
    while (ELEN(p) != 0) {
        klen = p[2];
        if (klen != 0) {
            /* match: each cast of klen keeps a sign extension */
            strncpy(key, p + 3, (int)klen);
            key[(s16)klen] = 0;
            link = srch_node(key, klen, &nd);
            if (nd->rec == p) {
                *link = nd->next;
                free_node(nd);
            }
        }
        p += ELEN(p);
    }
    clear_entid_tmpall(temp_page);
}

/* Writes the eight temporary pages to the dictionary; -1 when it cannot. */
// src: MH1 0x00243920
int write_temp(void) {
    if (seek_dic(0x1400) == -1) {
        return -1;
    }
    if (d_write(dic_fd, temp_pages, 0x2000) != 0x2000) {
        return -1;
    }
    return 0;
}

/* Writes word w with reading key to the temporary pages, in place of the record the reading had. */
/* @bug: when the reading belongs at the end of its list, srch_node gives no node and nd->rec is read from address 0. */
// src: MH1 0x00243BB0
int tmp_touroku(u8 *key, WD *w, int rt) {
    NODE *nd;
    NODE **link;
    NODE *n;
    u8 *rec;
    int need;
    int len;

    temp_updated = 1;
    link = srch_node(key, w->len, &nd);
    len = w->len;
    rec = nd->rec;
    if (rec[2] == len && ask_strncmp(key, rec + 3, len) == 0) {
        rec[2] = 0;
        *link = nd->next;
        clear_entid_tmp(tmpoffset(nd->rec));
        free_node(nd);
    }
    n = alloc_node();
    rec = alloc_record(need = newwdlen(w));   /* match: as two statements one instruction differs */
    set_record(rec, need, w, rt);
    link = srch_node(key, w->len, &nd);
    n->rec = rec;
    n->next = nd;
    *link = n;
    return 0;
}

u8 D_005E7A10[24] = { 0x8F, 0x45, 0x88, 0xEB, 0x93, 0xF3, 0x8E, 0x51, 0x8F, 0x5C, 0x95, 0x53, 0x90, 0xE7, 0x96, 0x9C, 0x89, 0xAD, 0x92, 0x9B, 0x00, 0x00, 0x00, 0x00 };
u8 *num_chars[3] = { (u8 *)D_005F8150, (u8 *)D_005F8170, D_005E7A10 };

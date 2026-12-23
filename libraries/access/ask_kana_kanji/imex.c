/* BOTH GAMES | libraries > access > ask kana kanji > imex.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the requests that convert the typed text, choose
   candidates and open the dictionary.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imex.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#include "capcom/types_4.h"

#define cur_len D_0023C120          /* the chosen clause's length */
#define cur_pos D_0023C124          /* and where it starts */
#define func_mode D_0023C1B0        /* 0 dictionary closed, 1 open, 3 converting */
#define gun_nkh D_0023C170          /* the candidate chosen, counted in its group */
#define gun_num D_0023C174          /* the candidates in the group */
#define kana_len D_0023C194         /* the typed characters */
#define lock_mode D_0023B7C0
#define im_state D_0023C0F0          /* the engine's state */

typedef struct BS BS;
typedef struct KH KH;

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
extern int cur_len, cur_pos, func_mode, gun_nkh, gun_num, kana_len, lock_mode;
extern u8 dic_name[128];

int strcpy();
void init_edit0();
int add_kana_buf();
int henkan();
int bunsetu_len();
void init_kouho();
int kh_count();
void get_kouhostr();
int next_gun();
int back_gun();
void wd_learn();
u8 *select_tostr();
u8 *select_subtostr();
void unify_khmem();
int count_byte_kana_buf();
int dic_open();
int dic_close();
int into_editing();
int syn_2to3();
int is_shift(u16 c);
int ask_sjis2jis();
int to_ucode();
int dic_touroku();
int dic_delete();

typedef struct WD {
    u8 *yomi;       /* 0x00 */
    s16 len;        /* 0x04 */
    s8 x06;
    u8 x07;
    u8 x08;
    u8 *tango;      /* 0x0C */
} WD;

extern int im_state;
extern u8 yomi_buf[];

/* Request: adds the text a[0] (when given) to the typed one and converts it all. Copies out the first clause (a[1])
   and the text after it (a[2]); returns the number of candidates, -1 when the dictionary is closed or the text too
   long. */
// src: MH1 0x00249540
int api_henkan(int *a) {
    u8 *in;
    u8 *clause;
    u8 *rest;

    if (func_mode == 0) {
        return -1;
    }
    in = (u8 *)a[0];
    clause = (u8 *)a[1];
    rest = (u8 *)a[2];
    if (in != 0) {
        if (func_mode >= 2) {
            init_edit0();
        }
        if (add_kana_buf(in) < 0) {
            return -1;
        }
    }
    if (kana_len <= 0) {
        *clause = 0;
        *rest = 0;
        return 0;
    }
    henkan(0, kana_len, 0, -1);
    cur_pos = 0;
    cur_len = bunsetu_len(0);
    init_kouho(0, 1);
    get_kouhostr(clause, rest);
    func_mode = 3;
    return kh_count(hchar[0].kh);
}

/* Copies the chosen clause to a and the text after it to b, as they are shown. */
// src: MH1 0x00249630
void get_kouhostr(u8 *a, u8 *b) {
    strcpy(a, select_subtostr(cur_pos, cur_len));
    strcpy(b, select_subtostr(cur_pos + cur_len, kana_len - cur_pos - cur_len));
}

/* Requests 20 and 21: chooses the previous or next candidate, going round at the ends, and copies out the clause and
   the text after it. Returns the candidate's number in its group. */
// src: MH1 0x002496A0
int api_movekh(int *a) {
    u8 *clause;
    u8 *rest;
    int n;

    if (func_mode != 3) {
        return 0;
    }
    clause = (u8 *)a[0];
    rest = (u8 *)a[1];
    switch (a[-1]) {
    case 20:
        if (gun_nkh > 0) {
            gun_nkh--;
        } else if (back_gun(0, 0) == 0) {
            init_kouho(0, 1);
            n = gun_num;
            while (next_gun(0, 0) != 0) {
                n += gun_num;
            }
            init_kouho(n - 1, 1);
        } else {
            gun_nkh = gun_num - 1;
        }
        break;
    case 21:
        if (gun_nkh < gun_num - 1) {
            gun_nkh++;
        } else if (next_gun(0, 0) == 0) {
            init_kouho(0, 1);
        }
        break;
    }
    get_kouhostr(clause, rest);
    return gun_nkh + 1;
}

/* Requests 22 and 23: shows the previous or next group of candidates and copies out the clause and the text after it.
   Returns the number of candidates in the group, 0 when there is no other. */
// src: MH1 0x00249800
int api_moveblk(int *a) {
    int fail;
    u8 *clause;
    u8 *rest;

    fail = 0;
    if (func_mode != 3) {
        return 0;
    }
    clause = (u8 *)a[0];
    rest = (u8 *)a[1];
    switch (a[-1]) {
    case 22:
        if (back_gun(0, 0) == 0) {
            fail = 1;
        }
        break;
    case 23:
        if (next_gun(0, 0) == 0) {
            fail = 1;
        }
        break;
    }
    get_kouhostr(clause, rest);
    if (fail != 0) {
        return 0;
    }
    return gun_num;
}

/* Request: accepts the whole conversion: learns it, copies its text to a[0] and starts over. */
// src: MH1 0x002498D0
int api_allfix(int *a) {
    u8 *out;

    if (func_mode != 3) {
        return -1;
    }
    out = (u8 *)a[0];
    wd_learn(0, kana_len);
    strcpy(out, select_tostr());
    init_edit0();
    func_mode = 1;
    return 0;
}

/* Request: accepts candidate a[0] of the group for the chosen clause. Copies its text to a[1] and goes on to the next
   clause: its text to a[2], the rest to a[3], its number of candidates to a[4]. Returns the typed length of the
   accepted clause, 0 for a number outside the group. */
// src: MH1 0x00249940
int api_select(int *a) {
    u8 *clause;
    u8 *rest;
    s16 *cnt;
    u8 *out;
    int bytes;
    int n;

    if (func_mode != 3) {
        return -1;
    }
    n = a[0];
    if (n <= 0 || gun_num < n) {
        return 0;
    }
    out = (u8 *)a[1];
    clause = (u8 *)a[2];
    rest = (u8 *)a[3];
    cnt = (s16 *)a[4];
    gun_nkh = n - 1;
    strcpy(out, select_subtostr(cur_pos, cur_len));
    unify_khmem(cur_pos, 1);
    bytes = count_byte_kana_buf(cur_pos, cur_len);
    cur_pos += cur_len;
    if (cur_pos >= kana_len) {
        *clause = 0;
        *rest = 0;
        *cnt = 0;
        return bytes;
    }
    cur_len = bunsetu_len(cur_pos);
    init_kouho(0, 1);
    get_kouhostr(clause, rest);
    *cnt = kh_count(hchar[cur_pos].kh);
    return bytes;
}

/* Request: opens the dictionary and goes to typing. Returns 1 for the dictionary's error -7, -1 while lock_mode is
   0. */
// src: MH1 0x00249A90
int api_dicopen(void) {
    if (lock_mode == 0) {
        return -1;
    }
    if (dic_open((char *)dic_name) == -7) {
        return 1;
    }
    into_editing(0);
    func_mode = 1;
    return 0;
}

/* Request: drops the conversion and closes the dictionary. */
// src: MH1 0x00249B00
int api_dicclose(void) {
    if (lock_mode == 0) {
        return -1;
    }
    init_edit0();
    dic_close();
    func_mode = 0;
    return 0;
}

/* Request: adds (a[-1] 0x1E) or deletes (0x1F) the user word a[2] read as the Shift-JIS kana a[1], of word class a[3]
   (syn_2to3). a[0] must be 0 or 1. Returns 0 when done, -1 when there was no such word to delete, 1 for a bad a[0],
   2 for a bad class, 3 for a character that is not kana, 4 when the dictionary is busy or the request failed. */
int func_005A4990(int *a) {
    int req;
    int hin;
    u8 *tango;
    u8 *s;
    s32 c;
    u8 *p;
    int i;
    u8 ch;
    u8 u;
    int r;
    WD w;

    if (im_state >= 2 || func_mode >= 2) {
        return 4;
    }
    req = a[-1];
    if (a[0] != 1 && a[0] != 0) {
        return 1;
    }
    s = (u8 *)a[1];
    tango = (u8 *)a[2];
    if ((hin = syn_2to3(a[3])) < 0) {
        return 2;
    }
    p = yomi_buf;
    i = 0;
    while ((ch = *s) != 0) {
        c = (u16)((ch << 8) | s[1]);
        if (!is_shift(c)) {
            return 3;
        }
        u = to_ucode((u16)ask_sjis2jis(c));
        if (u == 0) {
            return 3;
        }
        *p = u;
        i++;
        p++;
        s += 2;
    }
    *p = 0;
    w.yomi = yomi_buf;
    w.len = i;
    w.x07 = hin;
    w.tango = tango;
    w.x06 = 0;
    w.x08 = 0;
    if (req == 0x1E) {
        if (dic_touroku(&w) == 3) {
            return 0;
        }
    } else if (req == 0x1F) {
        r = dic_delete(&w);
        if (r == 3) {
            return 0;
        }
        if (r == 0) {
            return -1;
        }
    }
    return 4;
}
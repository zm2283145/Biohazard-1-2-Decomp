/* BOTH GAMES | libraries > access > ask kana kanji > imey_2.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the requests that make a clause longer or shorter and
   move between clauses.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imey.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_ver.h"

#define cur_len D_0023C120          /* the chosen clause's length */
#define cur_pos D_0023C124          /* and where it starts */
#define func_mode D_0023C1B0        /* 0 dictionary closed, 1 open, 3 converting */
#define kana_len D_0023C194         /* the typed characters */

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
extern int cur_len, cur_pos, func_mode, kana_len;

void save_fst_bslen();
void free_hchar();
int henkan();
void init_kouho();
void get_kouhostr();
int kh_count();
void unify_khmem();
int bunsetu_len();
void khmem_raw();

/* Request 33: makes the chosen clause a character longer and converts again from there. Copies the clause to a[0] and
   the text after it to a[1]; returns its number of candidates, 0 at the end of the text. */
// src: MH1 0x00249D90
int api_khlong(int *a) {
    u8 *clause;
    u8 *rest;

    if (func_mode != 3) {
        return -1;
    }
    clause = (u8 *)a[0];
    rest = (u8 *)a[1];
    if (cur_pos + cur_len >= kana_len) {
        return 0;
    }
    save_fst_bslen(cur_pos);
    free_hchar(cur_pos, kana_len, 1);
    cur_len++;
    henkan(cur_pos, kana_len, 1, cur_len);
    init_kouho(0, 1);
    get_kouhostr(clause, rest);
    return kh_count(hchar[cur_pos].kh);
}

/* Request 34: the same, a character shorter; 0 when only one is left. */
// src: MH1 0x00249E80
int api_khshort(int *a) {
    u8 *clause;
    u8 *rest;

    if (func_mode != 3) {
        return -1;
    }
    clause = (u8 *)a[0];
    rest = (u8 *)a[1];
    if (cur_len < 2) {
        return 0;
    }
    save_fst_bslen(cur_pos);
    free_hchar(cur_pos, kana_len, 1);
    cur_len--;
    henkan(cur_pos, kana_len, 1, cur_len);
    init_kouho(0, 1);
    get_kouhostr(clause, rest);
    return kh_count(hchar[cur_pos].kh);
}

/* Request 35: chooses the clause before and copies it out as request 33 does; 0 at the start of the text. */
// src: MH1 0x00249F60
int api_backbunsetu(int *a) {
    u8 *clause;
    u8 *rest;
    int pos;
    int len;

    len = 0;
    if (func_mode != 3) {
        return -1;
    }
    clause = (u8 *)a[0];
    rest = (u8 *)a[1];
    if (cur_pos == 0) {
        return 0;
    }
    unify_khmem(cur_pos, 0);
    pos = 0;
    while (pos < cur_pos) {
        len = bunsetu_len(pos);
        if (pos + len >= cur_pos) {
            break;
        }
        pos += len;
    }
    cur_pos = pos;
    cur_len = len;
    init_kouho(0, 1);
    get_kouhostr(clause, rest);
    return kh_count(hchar[cur_pos].kh);
}

/* Request 36: chooses the next clause; 0 at the end of the text. */
// src: MH1 0x0024A060
int api_nextbunsetu(int *a) {
    u8 *clause;
    u8 *rest;

    if (func_mode != 3) {
        return -1;
    }
    clause = (u8 *)a[0];
    rest = (u8 *)a[1];
    if (cur_pos + cur_len >= kana_len) {
        return 0;
    }
    unify_khmem(cur_pos, 0);
    cur_pos += cur_len;
    cur_len = bunsetu_len(cur_pos);
    init_kouho(0, 1);
    get_kouhostr(clause, rest);
    return kh_count(hchar[cur_pos].kh);
}

/* Requests 37 to 40: writes the chosen clause as it was typed, in katakana (37), hiragana (38) or the forms 3 and 4 of
   khmem_raw, and copies it out. */
// src: MH1 0x0024A130
int api_khhenkan(int *a) {
    int mode;
    u8 *clause;
    u8 *rest;

    if (func_mode != 3) {
        return -1;
    }
    clause = (u8 *)a[0];
    rest = (u8 *)a[1];
    switch (a[-1]) {
    case 37:
        mode = 2;
        break;
    case 38:
        mode = 1;
        break;
    case 39:
        mode = 3;
        break;
    case 40:
        mode = 4;
        break;
    default:
        mode = 4;
        break;
    }
    khmem_raw(mode);
    if (hchar[cur_pos].kh == 0) {
        return -1;
    }
    init_kouho(0, 1);
    get_kouhostr(clause, rest);
    return 0;
}

/* A request number without a function. */
// src: MH1 0x0024A230
int api_none(void) {
    return -1;
}

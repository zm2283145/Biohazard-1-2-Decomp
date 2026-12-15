/* BOTH GAMES | libraries > access > ask kana kanji > imew.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the buffer of typed characters, and the call of a
   request.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imew.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#include "capcom/types_4.h"

#define e_ustr D_0023C18C
#define ekana_buf D_0023C198
#define kana_len D_0023C194
#define p_ustr D_0023C190
#define pkana_buf D_0023C19C

/* a typed character */
typedef struct KANA {
    u16 ch;         /* 0x00: JIS code, or one byte */
    u16 pad;
    s32 n;          /* 0x04: its length in the typed text */
} KANA;

extern KANA kana_buf[39];
extern KANA *ekana_buf, *pkana_buf;     /* end of the typed characters, and where the next goes */
extern u8 *e_ustr, *p_ustr;             /* the same in their reading codes */
extern int kana_len;
extern int (*D_0034ABEC[])();           /* the requests' functions */

int ask_sjis2jis();
int to_ucode();
int is_kanji();
int bytesin_kana_buf();

/* Adds the Shift JIS text s to the typed characters, with their reading codes. Returns how many there are now, or -1
   when they would pass 36 characters or 79 bytes. */
// src: MH1 0x00249120
int add_kana_buf(u8 *s) {
    KANA *kb;
    u8 *us;
    int len;
    int bytes;
    int lead;
    int code;
    int c;

    kb = pkana_buf;
    lead = 0;
    us = p_ustr;
    len = kana_len;
    bytes = bytesin_kana_buf(kana_buf, kb);
    while ((c = *s) != 0) {
        if (lead != 0) {
            code = ask_sjis2jis((((lead & 0xFFFF) << 8) | (c & 0xFF)) & 0xFFFF) & 0xFFFF;
            if (code != 0) {
                if (len >= 0x24 || bytes >= 0x4E) {
                    return -1;
                }
                kb->ch = code;
                kb->n = 2;
                kb++;
                *us = to_ucode(code);
                len++;
                us++;
                bytes += 2;
            }
            lead = 0;
        } else if (is_kanji(c) != 0) {
            lead = *s;
        } else {
            if ((*s >= 0x20 && *s < 0x7F) || (*s >= 0xA0 && *s < 0xE0)) {
                if (len >= 0x24 || bytes >= 0x4F) {
                    return -1;
                }
                kb->ch = *s;
                kb->n = 1;
                len++;
                bytes++;
                *us = 0;
                kb++;
                us++;
                lead = 0;
            }
        }
        s++;
    }
    pkana_buf = kb;
    ekana_buf = kb;
    kana_len = len;
    p_ustr = us;
    e_ustr = us;
    return len;
}

/* Returns the bytes the characters from a to b take: 2 for a JIS code, else 1. */
// src: MH1 0x002492C0
int bytesin_kana_buf(KANA *a, KANA *b) {
    int bytes = 0;

    for (; a < b; a++) {
        if (a->ch & 0xFF00) {
            bytes += 2;
        } else {
            bytes += 1;
        }
    }
    return bytes;
}

/* Returns the typed length of the n characters from number a on. */
// src: MH1 0x00249310
int count_byte_kana_buf(int a, int n) {
    KANA *p = &kana_buf[a];
    int bytes = 0;

    while (n > 0) {
        bytes += p->n;
        n--;
        p++;
    }
    return bytes;
}

/* Runs a request: its number (1 to 0x3F) picks the function, which gets what follows it. -1 for another number. */
// src: MH1 0x00249350
int api_funcent(int *req) {
    int cmd;

    cmd = *req;
    if (cmd <= 0 || (u32)cmd > 0x3F) {
        return -1;
    }
    return D_0034ABEC[cmd](req + 1);
}

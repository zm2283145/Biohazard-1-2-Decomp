/* BOTH GAMES | libraries > access > ask kana kanji > ime_word.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the kana input method's call that adds or deletes a
   dictionary word.
   Build: every finished function here compiles to the game's bytes; the draft under NON_MATCHING do not yet.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#include "common.h"

/* The word handed to the dictionary. */
typedef struct WD {
    u8 *yomi;       /* 0x00 reading, in kana codes */
    s16 len;        /* 0x04 */
    s8 x06;
    u8 x07;         /* part of speech */
    u8 x08;
    u8 *tango;      /* 0x0C the word itself */
} WD;

extern s32 D_0023C0F0;              /* the input method's state */
extern s32 D_0023C1B0;              /* and the function mode */
extern u8 yomi_buf[80];

int syn_2to3(int n);
int is_shift(int c);
int ask_sjis2jis(int c);
int to_ucode(int c);
int dic_touroku(WD *w);
int dic_delete(WD *w);

#ifdef NON_MATCHING   /* registers: the byte count and the two-byte code take each other's */
/* Call 0x1E adds and 0x1F deletes the word in a: a[0] the mode, a[1] the reading in Shift-JIS, a[2] the word, a[3]
   the part of speech, a[-1] the call number. */
int func_005A4990(int *a) {
    WD w;
    int call;
    int hinshi;
    int tango;
    u8 *src;
    int i;
    u8 *dst;
    u16 c;
    u8 kana;
    int result;

    if (D_0023C0F0 >= 2 || D_0023C1B0 >= 2) {
        return 4;
    }
    call = a[-1];
    if (a[0] != 1 && a[0] != 0) {
        return 1;
    }
    src = (u8 *)a[1];
    tango = a[2];
    if ((hinshi = syn_2to3(a[3])) < 0) {
        return 2;
    }
    dst = yomi_buf;
    for (i = 0; *src != 0; i++, src += 2) {
        c = ((u8)*src << 8) | src[1];
        if (!is_shift(c)) {
            return 3;
        }
        kana = to_ucode((u16)ask_sjis2jis(c));
        if (kana == 0) {
            return 3;
        }
        *dst++ = kana;
    }
    *dst = 0;
    w.len = i;
    w.yomi = yomi_buf;
    w.x07 = hinshi;
    w.tango = (u8 *)tango;
    w.x06 = 0;
    w.x08 = 0;
    if (call == 0x1E) {
        if (dic_touroku(&w) == 3) {
            return 0;
        }
    } else if (call == 0x1F) {
        result = dic_delete(&w);
        if (result == 3) {
            return 0;
        }
        if (result == 0) {
            return -1;
        }
    }
    return 4;
}
#endif

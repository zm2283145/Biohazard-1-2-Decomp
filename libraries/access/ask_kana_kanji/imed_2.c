/* BOTH GAMES | libraries > access > ask kana kanji > imed_2.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the edit window's width and the typing buffers.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imed.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#include "capcom/types_4.h"

#define cinpc_buf D_0023C1A4
#define e_ustr D_0023C18C
#define einpc_buf D_0023C1A0
#define ekana_buf D_0023C198
#define kana_len D_0023C194
#define p_ustr D_0023C190
#define pinpc_buf D_0023C1AC
#define pkana_buf D_0023C19C
#define qinpc_buf D_0023C1A8

typedef struct KANA {
    u16 ch;         /* 0x00 */
    u16 pad;
    s32 n;          /* 0x04 number of input chars */
} KANA;

extern u8 kana_ustr[39];
extern KANA kana_buf[39];
extern u16 inpc_buf[100];
extern u16 *einpc_buf, *cinpc_buf, *qinpc_buf, *pinpc_buf;
extern KANA *ekana_buf, *pkana_buf;
extern u8 *e_ustr, *p_ustr;
extern int kana_len;

/* Returns the width of the edit window. */
// src: MH1 0x0023F1B0
int nwin_length() {
    return 0x48;
}

/* Empties the typing buffers: every pointer into them goes back to the start. */
// src: MH1 0x0023F1C0
void init_roman(void) {
    kana_len = 0;
    einpc_buf = inpc_buf;
    cinpc_buf = inpc_buf;
    qinpc_buf = inpc_buf;
    pinpc_buf = inpc_buf;
    ekana_buf = kana_buf;
    pkana_buf = kana_buf;
    e_ustr = kana_ustr;
    p_ustr = kana_ustr;
}

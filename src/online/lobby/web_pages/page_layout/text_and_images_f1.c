/* FILE 1 ONLY | online > lobby > web pages > page layout > text_and_images_f1.c */
/* NETWK.BIN: the end of a line whose text is full. File 1's own; those that both games share are in src/.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z127.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */
#define bsw D_0023C0A8

#include "capcom/lobby_a.h"
#include "capcom/html.h"

extern s32 bsw;
#define gHtml ((HtmlState *)bsw)
#define gCharClass gAttrCharClass
extern u8 gCharClass[256];
#define Layout_Flush tagoutprintf3
#define Layout_TextFull tagoutprintf2
void Layout_Flush(u8 *text);

#pragma push
#pragma optimization_level 3
#ifdef NON_MATCHING   /* 6 of 60 words: the length, the last index and the loop copy of i take other registers. With n as a u16 only its load differs (lhu for lw). */
/* Lays out the pending text when text[] is full, keeping a Shift-JIS lead byte left at its end for the next text. */
void Layout_TextFull(u8 *text) {
    u8 i = 0;
    u8 ch = 0;
    s32 n;
    s32 last;
    u8 next;
    u8 *src;

    n = gHtml->textLen;
    last = n - 1;
    for (i = 0; i < last; i++) {
        if (gCharClass[text[i]] & HTML_CHAR_SJIS_LEAD) {
            i++;
        }
    }
    if (i == last) {
        src = (u8 *)(n + (s32)text);
        next = src[-1];
        if (gCharClass[next] & HTML_CHAR_SJIS_LEAD) {
            src[-1] = 0;
            ch = next;
        }
    }
    Layout_Flush(text);
    if (ch == 0) {
        gHtml->textLen = 0;
        text[0] = 0;
    } else {
        gHtml->textLen = 1;
        text[0] = ch;
        text[1] = 0;
    }
}
#endif

#pragma pop

/* FILE 1 ONLY | online > lobby > web pages > html tags > character_entities_f1.c */
/* NETWK.BIN: the characters a page writes by name: &lt; &gt; &quot; &amp; and &nbsp;.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_aq.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */
#define gHtml D_0023C0A8

#include "capcom/html.h"

void tagoutprintf2(u8 *text);

/* Adds character c to the waiting text, which is laid out first when it is full. */
#define ADD_ENTITY(c)                       \
    if (gHtml->textLen > HTML_TEXT_FULL) {  \
        tagoutprintf2(gHtml->text);         \
    }                                       \
    text[gHtml->textLen++] = (c);           \
    text[gHtml->textLen] = 0;               \
    return 0

/* &lt; */
// src: MH1 0x005FFD90
s32 tagAct_500(u8 **cur, u8 *text) {
    ADD_ENTITY('<');
}

/* &gt; */
// src: MH1 0x005FFE00
s32 tagAct_501(u8 **cur, u8 *text) {
    ADD_ENTITY('>');
}

/* &quot; */
// src: MH1 0x005FFE70
s32 tagAct_502(u8 **cur, u8 *text) {
    ADD_ENTITY('"');
}

/* &amp; */
// src: MH1 0x005FFEE0
s32 tagAct_503(u8 **cur, u8 *text) {
    ADD_ENTITY('&');
}

/* &nbsp; */
// src: MH1 0x005FFF50
s32 tagAct_504(u8 **cur, u8 *text) {
    ADD_ENTITY(HTML_CHAR_NBSP);
}

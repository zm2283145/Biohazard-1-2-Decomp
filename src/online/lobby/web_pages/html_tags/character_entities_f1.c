/* FILE 1 ONLY | online > lobby > web pages > html tags > character_entities_f1.c */
/* NETWK.BIN: the characters a page writes by name: &lt; &gt; &quot; &amp; and &nbsp;.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_aq.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */

#include "capcom/html.h"


/* Adds character c to the waiting text, which is laid out first when it is full. */
#define ADD_ENTITY(c)                       \
    if (gHtml->textLen > HTML_TEXT_FULL) {  \
        tagoutprintf2(gHtml->text);         \
    }                                       \
    text[gHtml->textLen++] = (c);           \
    text[gHtml->textLen] = 0;               \
    return 0

/* &lt;
   File 1 JP/US only.
   File 1 only. */
// src: MH1 0x005FFD90
s32 add_less_than_entity(u8 **cur, u8 *text) {
    ADD_ENTITY('<');
}

/* &gt;
   File 1 JP/US only.
   File 1 only. */
// src: MH1 0x005FFE00
s32 add_greater_than_entity(u8 **cur, u8 *text) {
    ADD_ENTITY('>');
}

/* &quot;
   File 1 JP/US only.
   File 1 only. */
// src: MH1 0x005FFE70
s32 add_quote_entity(u8 **cur, u8 *text) {
    ADD_ENTITY('"');
}

/* &amp;
   File 1 JP/US only.
   File 1 only. */
// src: MH1 0x005FFEE0
s32 add_ampersand_entity(u8 **cur, u8 *text) {
    ADD_ENTITY('&');
}

/* &nbsp;
   File 1 JP/US only.
   File 1 only. */
// src: MH1 0x005FFF50
s32 add_nbsp_entity(u8 **cur, u8 *text) {
    ADD_ENTITY(HTML_CHAR_NBSP);
}

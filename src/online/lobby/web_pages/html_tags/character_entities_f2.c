/* FILE 2 ONLY | online > lobby > web pages > html tags > character_entities_f2.c */
/* NETWK.BIN: the characters a page writes by name: &lt; &gt; &quot; &amp; &nbsp; and &#039;. File 2's own copies:
   the same C as File 1's functions, with File 2's addresses.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_aq.c.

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

/* &lt;
   File 2 only. */
s32 add_less_than_entity(u8 **cur, u8 *text) {
    ADD_ENTITY('<');
}

/* &gt;
   File 2 only. */
s32 add_greater_than_entity(u8 **cur, u8 *text) {
    ADD_ENTITY('>');
}

/* &quot;
   File 2 only. */
s32 add_quote_entity(u8 **cur, u8 *text) {
    ADD_ENTITY('"');
}

/* &amp;
   File 2 only. */
s32 add_ampersand_entity(u8 **cur, u8 *text) {
    ADD_ENTITY('&');
}

/* &nbsp;
   File 2 only. */
s32 add_nbsp_entity(u8 **cur, u8 *text) {
    ADD_ENTITY(HTML_CHAR_NBSP);
}

/* &#039;
   File 2 only. */
s32 add_apostrophe_entity(u8 **cur, u8 *text) {
    ADD_ENTITY('\'');
}

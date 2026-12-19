/* FILE 1 ONLY | online > lobby > web pages > drawing > adding_page_items_f1.c */
/* NETWK.BIN: adds a choice to a drop-down list. File 1's own; those that both games share are in src/. */
#define gHtml D_0023C0A8

#include "common.h"
#include "capcom/html.h"

extern u8 gAttrCharClass[]; /* the character classes: bit 1 is white space */
int strlen(const char *);
void stockMiddlePulldown(u8 *name, char *value, u8 selected);

/* Tells whether c is white space, by the character class table: bit 1 of a character's class.
   File 1 only. */
static inline s32 IsSpace(u8 c) {
    return gAttrCharClass[c] & 2;
}

/* Skips the white space at the start of an option's text and cuts it off at the end, remembers the longest text
   of the list and, when this is the drawing pass outside a frame, adds the option with its value and its selected flag,
   then clears the flag.
   File 1 only. */
void add_dropdown_option_text(u8 *text) {
    u8 *end;
    u16 len;
    u8 c;

    /* match: the end test is built as a value and flipped before the branch; `*text != 0` branches on the byte */
    while (!(((c = *text) != 0) ^ 1) && IsSpace(c)) {
        text++;
    }
    len = strlen((char *)text);
    if (len != 0) {
        /* match: the mask makes the second 16-bit truncation the original has */
        end = text + ((len & 0xFFFF) - 1);
        while (*end == 0x20 || *end == 9) {
            *end = 0;
            end--;
        }
    }
    len = strlen((char *)text);
    if (gHtml->selectWidth < len) {
        gHtml->selectWidth = len;
    }
    if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
        stockMiddlePulldown(text, gHtml->option.value, gHtml->option.selected);
        gHtml->option.selected = 0;
    }
}

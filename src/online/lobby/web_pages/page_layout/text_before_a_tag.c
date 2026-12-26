/* BOTH GAMES | online > lobby > web pages > page layout > text_before_a_tag.c */
/* NETWK.BIN: the browser's tag parser handing on its buffered text. */

#include "common.h"
#include "capcom/html.h"
#include "html_tag_handlers.h"
#include "text_before_a_tag_decls.h"


/* Hands the text the tag parser has buffered (text, gHtml->textLen bytes) on to tagoutprintf3 to be laid out, as the
   parser reaches a tag. A last byte that is only the first half of a two-byte (Shift-JIS) character is held back: it
   becomes the first byte of the next buffer, so no character is cut in two.
   File 1 JP/US + File 2 only.
   Both games. */
void tagoutprintf2(u8 *text) {
    u8 lead = 0;
    u8 i;
    s32 last = gHtml->textLen - 1;

    for (i = 0; i < last; i++) {
        if (gAttrCharClass[text[i]] & 1) {
            i++;
        }
    }
    if (i == last) {
        /* match: added as integers; as pointer arithmetic the operands of the add swap */
        u8 *end = (u8 *)(gHtml->textLen + (s32)text);

        if (gAttrCharClass[end[-1]] & 1) {
            lead = end[-1];
            end[-1] = 0;
        }
    }
    tagoutprintf3(text);
    if (lead == 0) {
        gHtml->textLen = 0;
        text[0] = 0;
    } else {
        gHtml->textLen = 1;
        text[0] = lead;
        text[1] = 0;
    }
}

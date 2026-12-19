/* BOTH GAMES | online > lobby > web pages > page layout > text_before_a_tag.c */
/* NETWK.BIN: the browser's tag parser handing on its buffered text. */
#define gTagParser D_0023C0A8

#include "common.h"
#include "tag_parser.h"

extern u8 gAttrCharClass[];     /* bit 0: the first byte of a two-byte character */

void lay_out_text(u8 *text);

/* Hands the text the tag parser has buffered (text, gTagParser->len bytes) on to lay_out_text to be laid out, as the
   parser reaches a tag. A last byte that is only the first half of a two-byte (Shift-JIS) character is held back: it
   becomes the first byte of the next buffer, so no character is cut in two.
   Both games. */
void tagoutprintf2(u8 *text) {
    u8 lead = 0;
    u8 i;
    s32 last = gTagParser->len - 1;

    for (i = 0; i < last; i++) {
        if (gAttrCharClass[text[i]] & 1) {
            i++;
        }
    }
    if (i == last) {
        /* match: added as integers; as pointer arithmetic the operands of the add swap */
        u8 *end = (u8 *)(gTagParser->len + (s32)text);

        if (gAttrCharClass[end[-1]] & 1) {
            lead = end[-1];
            end[-1] = 0;
        }
    }
    lay_out_text(text);
    if (lead == 0) {
        gTagParser->len = 0;
        text[0] = 0;
    } else {
        gTagParser->len = 1;
        text[0] = lead;
        text[1] = 0;
    }
}

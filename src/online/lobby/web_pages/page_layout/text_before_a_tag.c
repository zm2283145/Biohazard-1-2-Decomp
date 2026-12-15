/* BOTH GAMES | online > lobby > web pages > page layout > text_before_a_tag.c */
/* NETWK.BIN: the browser's tag parser handing on its buffered text. */
#include "common.h"

/* The tag parser's work: len is how much text it has buffered. */
typedef struct {
    u8 unk0[4];
    s32 len;
} TagWork;

extern u8 *D_0023C0A8;
extern u8 gAttrCharClass[];     /* bit 0: the first byte of a two-byte character */

void tagoutprintf3(u8 *text);

/* Flushes the buffered text to tagoutprintf3, holding back a last byte that is only the first half of a two-byte
   character so it starts the next buffer. */
void tagoutprintf2(u8 *text) {
    u8 lead = 0;
    u8 i;
    s32 last = ((TagWork *)D_0023C0A8)->len - 1;

    for (i = 0; i < last; i++) {
        if (gAttrCharClass[text[i]] & 1) {
            i++;
        }
    }
    if (i == last) {
        /* match: added as integers; as pointer arithmetic the operands of the add swap */
        u8 *end = (u8 *)(((TagWork *)D_0023C0A8)->len + (s32)text);

        if (gAttrCharClass[end[-1]] & 1) {
            lead = end[-1];
            end[-1] = 0;
        }
    }
    tagoutprintf3(text);
    if (lead == 0) {
        ((TagWork *)D_0023C0A8)->len = 0;
        text[0] = 0;
    } else {
        ((TagWork *)D_0023C0A8)->len = 1;
        text[0] = lead;
        text[1] = 0;
    }
}

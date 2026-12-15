/* FILE 1 ONLY | online > lobby > web pages > drawing > adding_page_items_f1.c */
/* NETWK.BIN: adds a choice to a drop-down list. File 1's own; those that both games share are in src/. */
#define bsw D_0023C0A8

#include "capcom/lobby_f.h"

extern u8 gAttrCharClass[]; /* the character classes: bit 1 is white space */
extern u8 *bsw;
int strlen(const char *);
void stockMiddlePulldown(u8 *name, char *value, u8 selected);

static inline s32 IsSpace(u8 c) {
    return gAttrCharClass[c] & 2;
}

/* Skips the white space at the start of an option's text and cuts it off at the end, remembers the longest text
   (bsw + 0x18) and, when nothing is blocked, adds the option with its value (bsw + 0x7F1) and its selected flag
   (bsw + 0x8F1), then clears the flag. */
void Disp_Send_PullDown(u8 *text) {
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
    if (F(u16, bsw, 0x18) < len) {
        F(u16, bsw, 0x18) = len;
    }
    if (F(s8, bsw, 0x186) == 0 && F(u8, bsw, 0xE96B) == 0) {
        stockMiddlePulldown(text, (char *)bsw + 0x7F1, F(u8, bsw, 0x8F1));
        F(u8, bsw, 0x8F1) = 0;
    }
}
